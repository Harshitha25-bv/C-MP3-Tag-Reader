#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "edit.h"
#include "common.h"

// Validate command line arguments

int read_and_validate_edit(char *filename, char *option, char *value, EditInfo *e)
{
    if(filename == NULL || strstr(filename, ".mp3") == NULL)
    {
        printf("Invalid MP3 filename\n");
        return 0;
    }

    if(option == NULL || value == NULL || strlen(value) == 0)
    {
        printf("Invalid edit arguments\n");
        return 0;
    }

    if(strcmp(option, "-t") != 0 && strcmp(option, "-a") != 0 && strcmp(option, "-A") != 0 && strcmp(option, "-y") != 0 && strcmp(option, "-g") != 0 && strcmp(option, "-c") != 0)
    {
        printf("Invalid edit option\n");
        return 0;
    }

    // Validate year

    if(strcmp(option, "-y") == 0)
    {
        if(strlen(value) != 4)
        {
            printf("Year must contain 4 digits\n");
            return 0;
        }

        for(int i = 0; i < 4; i++)
        {
            if(!isdigit((unsigned char)value[i]))
            {
                printf("Invalid year\n");
                return 0;
            }
        }
    }

    e->file_name = filename;
    e->edit_option = option;
    e->new_value = value;
    e->found = 0;

    return 1;
}

// Open original and temporary files

int open_files_edit(EditInfo *e)
{
    e->fp = fopen(e->file_name, "rb");

    if(e->fp == NULL)
    {
        printf("Unable to open MP3 file\n");
        return 0;
    }

    e->fp1 = fopen(TEMP_FILE, "wb");

    if(e->fp1 == NULL)
    {
        printf("Unable to create temporary file\n");
        fclose(e->fp);
        e->fp = NULL;
        return 0;
    }

    return 1;
}

// Check ID3 header

int check_ID3_tag_edit(EditInfo *e)
{
    rewind(e->fp);

    if(fread(e->header, 1, 10, e->fp) != 10)
    {
        printf("Unable to read ID3 header\n");
        return 0;
    }

    if(e->header[0] != 'I' || e->header[1] != 'D' || e->header[2] != '3')
    {
        printf("ID3 tag not found\n");
        return 0;
    }

    if(e->header[3] != 3)
    {
        printf("Only ID3v2.3 is supported\n");
        return 0;
    }

    if(e->header[5] & 0xC0)
    {
        printf("Extended header or unsynchronisation is not supported\n");
        return 0;
    }

    return 1;
}

// Read ID3 tag size

int read_tag_size_edit(EditInfo *e)
{
    long file_size = 0;

    e->tag_size = read_syncsafe(&e->header[6]);

    if(fseek(e->fp, 0, SEEK_END) != 0)
    {
        return 0;
    }

    file_size = ftell(e->fp);

    if(file_size < 10 || e->tag_size > file_size - 10)
    {
        printf("Invalid ID3 tag size\n");
        return 0;
    }

    return 1;
}

// Convert edit option to frame ID

int get_frame_id(EditInfo *e)
{
    if(strcmp(e->edit_option, "-t") == 0)
    {
        strcpy(e->target_frame, "TIT2");
    }
    else if(strcmp(e->edit_option, "-a") == 0)
    {
        strcpy(e->target_frame, "TPE1");
    }
    else if(strcmp(e->edit_option, "-A") == 0)
    {
        strcpy(e->target_frame, "TALB");
    }
    else if(strcmp(e->edit_option, "-y") == 0)
    {
        strcpy(e->target_frame, "TYER");
    }
    else if(strcmp(e->edit_option, "-g") == 0)
    {
        strcpy(e->target_frame, "TCON");
    }
    else if(strcmp(e->edit_option, "-c") == 0)
    {
        strcpy(e->target_frame, "COMM");
    }
    else
    {
        return 0;
    }

    return 1;
}

// Copy ID3 header

int copy_header(EditInfo *e)
{
    rewind(e->fp);

    if(fwrite(e->header, 1, 10, e->fp1) != 10)
    {
        return 0;
    }

    if(fseek(e->fp, 10, SEEK_SET) != 0)
    {
        return 0;
    }

    return 1;
}

// Copy required number of bytes

static int copy_bytes(FILE *fp, FILE *fp1, unsigned int size)
{
    unsigned char buffer[1024];
    unsigned int bytes = 0;

    while(size > 0)
    {
        bytes = size > sizeof(buffer) ? sizeof(buffer) : size;

        if(fread(buffer, 1, bytes, fp) != bytes)
        {
            return 0;
        }

        if(fwrite(buffer, 1, bytes, fp1) != bytes)
        {
            return 0;
        }

        size -= bytes;
    }

    return 1;
}

// Calculate new frame size

static void calculate_new_frame_size(EditInfo *e)
{
    if(strcmp(e->target_frame, "COMM") == 0)
    {
        e->new_frame_size = strlen(e->new_value) + 5;
    }
    else
    {
        e->new_frame_size = strlen(e->new_value) + 1;
    }
}

// Write new frame header

static int write_frame_header(EditInfo *e, unsigned int size)
{
    unsigned char frame_size[4];
    unsigned char flags[2] = {0, 0};

    write_big_endian(frame_size, size);

    if(fwrite(e->target_frame, 1, 4, e->fp1) != 4)
    {
        return 0;
    }

    if(fwrite(frame_size, 1, 4, e->fp1) != 4)
    {
        return 0;
    }

    if(fwrite(flags, 1, 2, e->fp1) != 2)
    {
        return 0;
    }

    return 1;
}

// Write new frame data

static int write_new_frame_data(EditInfo *e)
{
    unsigned char encoding = 0;
    unsigned int length = strlen(e->new_value);

    if(fwrite(&encoding, 1, 1, e->fp1) != 1)
    {
        return 0;
    }

    // Write comment language and description

    if(strcmp(e->target_frame, "COMM") == 0)
    {
        if(fwrite("eng", 1, 3, e->fp1) != 3)
        {
            return 0;
        }

        if(fputc(0, e->fp1) == EOF)
        {
            return 0;
        }
    }

    if(fwrite(e->new_value, 1, length, e->fp1) != length)
    {
        return 0;
    }

    return 1;
}

// Write new frame

static int write_new_frame(EditInfo *e)
{
    calculate_new_frame_size(e);

    if(write_frame_header(e, e->new_frame_size) == 0)
    {
        return 0;
    }

    if(write_new_frame_data(e) == 0)
    {
        return 0;
    }

    e->old_frame_size = 0;
    e->found = 1;

    printf("\nFrame Added : %s\n", e->target_frame);
    printf("New Frame Size : %u\n", e->new_frame_size);

    return 1;
}

// Process one frame

int process_frame(EditInfo *e, unsigned int remaining)
{
    unsigned char frame_header[10];
    unsigned int old_size = 0;

    e->frame_size = 0;

    if(remaining < 10)
    {
        return 0;
    }

    if(fread(frame_header, 1, 10, e->fp) != 10)
    {
        return 0;
    }

    memcpy(e->frame_id, frame_header, 4);
    e->frame_id[4] = '\0';

    // Check padding

    if(e->frame_id[0] == '\0')
    {
        if(e->found == 0)
        {
            if(write_new_frame(e) == 0)
            {
                return 0;
            }
        }

        if(fwrite(frame_header, 1, 10, e->fp1) != 10)
        {
            return 0;
        }

        return -1;
    }

    // Read frame size

    old_size = read_big_endian(&frame_header[4]);
    e->frame_size = old_size;

    if(old_size > remaining - 10)
    {
        printf("Invalid frame size\n");
        return 0;
    }

    // Check selected frame

    if(strcmp(e->frame_id, e->target_frame) == 0 && e->found == 0)
    {
        if(frame_header[8] != 0 || frame_header[9] != 0)
        {
            printf("Frame with special flags cannot be edited\n");
            return 0;
        }

        calculate_new_frame_size(e);
        e->old_frame_size = old_size;

        printf("\nFrame Found : %s\n", e->frame_id);
        printf("Old Frame Size : %u\n", old_size);
        printf("New Frame Size : %u\n", e->new_frame_size);

        if(write_frame_header(e, e->new_frame_size) == 0)
        {
            return 0;
        }

        if(write_new_frame_data(e) == 0)
        {
            return 0;
        }

        if(fseek(e->fp, old_size, SEEK_CUR) != 0)
        {
            return 0;
        }

        e->found = 1;

        printf("Tag data replaced successfully\n");
    }
    else
    {
        if(fwrite(frame_header, 1, 10, e->fp1) != 10)
        {
            return 0;
        }

        if(copy_bytes(e->fp, e->fp1, old_size) == 0)
        {
            return 0;
        }
    }

    return 1;
}

// Process all ID3 frames

int process_all_frames(EditInfo *e)
{
    unsigned int bytes_read = 0;
    unsigned int remaining = 0;
    int ret = 0;

    while(bytes_read < e->tag_size)
    {
        remaining = e->tag_size - bytes_read;

        if(remaining < 10)
        {
            if(e->found == 0)
            {
                if(write_new_frame(e) == 0)
                {
                    return 0;
                }
            }

            if(copy_bytes(e->fp, e->fp1, remaining) == 0)
            {
                return 0;
            }

            bytes_read += remaining;
            break;
        }

        ret = process_frame(e, remaining);

        if(ret == 0)
        {
            return 0;
        }

        if(ret == -1)
        {
            remaining = e->tag_size - bytes_read - 10;

            if(copy_bytes(e->fp, e->fp1, remaining) == 0)
            {
                return 0;
            }

            bytes_read = e->tag_size;
            break;
        }

        bytes_read += 10 + e->frame_size;
    }

    if(e->found == 0)
    {
        if(write_new_frame(e) == 0)
        {
            return 0;
        }
    }

    return bytes_read == e->tag_size;
}

// Copy remaining MP3 audio data

int copy_remaining_data(EditInfo *e)
{
    unsigned char buffer[1024];
    size_t bytes = 0;

    while((bytes = fread(buffer, 1, sizeof(buffer), e->fp)) > 0)
    {
        if(fwrite(buffer, 1, bytes, e->fp1) != bytes)
        {
            return 0;
        }
    }

    if(ferror(e->fp))
    {
        return 0;
    }

    return 1;
}

// Update ID3 tag size

int update_tag_size(EditInfo *e)
{
    long new_size = 0;
    long position = 0;

    new_size = (long)e->tag_size - (long)e->old_frame_size + (long)e->new_frame_size;

    // Add frame header size when inserting a new frame

    if(e->old_frame_size == 0)
    {
        new_size += 10;
    }

    if(new_size < 0 || new_size > 0x0FFFFFFF)
    {
        printf("Invalid new tag size\n");
        return 0;
    }

    position = ftell(e->fp1);

    if(position < 0)
    {
        return 0;
    }

    write_syncsafe(&e->header[6], (unsigned int)new_size);

    if(fseek(e->fp1, 0, SEEK_SET) != 0)
    {
        return 0;
    }

    if(fwrite(e->header, 1, 10, e->fp1) != 10)
    {
        return 0;
    }

    if(fseek(e->fp1, position, SEEK_SET) != 0)
    {
        return 0;
    }

    return 1;
}

// Replace original MP3 file

int replace_original_file(EditInfo *e)
{
    if(fclose(e->fp) != 0)
    {
        e->fp = NULL;
        return 0;
    }

    e->fp = NULL;

    if(fclose(e->fp1) != 0)
    {
        e->fp1 = NULL;
        return 0;
    }

    e->fp1 = NULL;

    if(rename(TEMP_FILE, e->file_name) != 0)
    {
        printf("Unable to replace original file\n");
        return 0;
    }

    return 1;
}

// Complete edit operation

int edit(char *filename, char *option, char *value)
{
    EditInfo e;

    memset(&e, 0, sizeof(e));

    if(read_and_validate_edit(filename, option, value, &e) == 0)
    {
        return 0;
    }

    if(get_frame_id(&e) == 0)
    {
        return 0;
    }

    if(open_files_edit(&e) == 0)
    {
        return 0;
    }

    if(check_ID3_tag_edit(&e) == 0)
    {
        goto error;
    }

    if(read_tag_size_edit(&e) == 0)
    {
        goto error;
    }

    printf("\nEditing Frame : %s\n", e.target_frame);
    printf("New Value : %s\n", e.new_value);

    if(copy_header(&e) == 0)
    {
        goto error;
    }

    if(process_all_frames(&e) == 0)
    {
        printf("Unable to process ID3 frames\n");
        goto error;
    }

    if(update_tag_size(&e) == 0)
    {
        goto error;
    }

    if(copy_remaining_data(&e) == 0)
    {
        printf("Unable to copy audio data\n");
        goto error;
    }

    if(replace_original_file(&e) == 0)
    {
        goto error;
    }

    printf("\nTag updated successfully\n");
    printf("File updated successfully\n");

    return 1;

error:

    if(e.fp != NULL)
    {
        fclose(e.fp);
    }

    if(e.fp1 != NULL)
    {
        fclose(e.fp1);
    }

    remove(TEMP_FILE);

    return 0;
}
