#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"
#include "common.h"

// Validate MP3 filename

int read_and_validate_view(char *filename, ViewInfo *v)
{
    if(filename == NULL || strstr(filename, ".mp3") == NULL)
    {
        printf("Invalid MP3 filename\n");
        return 0;
    }

    v->file_name = filename;
    return 1;
}

// Open MP3 file

int open_file_view(ViewInfo *v)
{
    v->fp = fopen(v->file_name, "rb");

    if(v->fp == NULL)
    {
        printf("File not found\n");
        return 0;
    }

    return 1;
}

// Check ID3 header

int check_ID3_tag(ViewInfo *v)
{
    rewind(v->fp);

    if(fread(v->header, 1, 10, v->fp) != 10)
    {
        printf("Unable to read ID3 header\n");
        return 0;
    }

    if(v->header[0] != 'I' || v->header[1] != 'D' || v->header[2] != '3')
    {
        printf("ID3 tag not found\n");
        return 0;
    }

    if(v->header[3] != 3)
    {
        printf("Only ID3v2.3 is supported\n");
        return 0;
    }

    if(v->header[5] & 0xC0)
    {
        printf("Extended header or unsynchronisation is not supported\n");
        return 0;
    }

    return 1;
}

// Decode text data

static void decode_text(unsigned char *data, unsigned int size, unsigned int start, unsigned char encoding, char *text, int max)
{
    unsigned int i = start;
    int j = 0;
    int big = 0;

    text[0] = '\0';

    // Encoding 0 and 3

    if(encoding == 0 || encoding == 3)
    {
        while(i < size && j < max - 1)
        {
            if(data[i] == 0)
            {
                break;
            }

            text[j++] = data[i++];
        }
    }

    // UTF-16 encoding

    else if(encoding == 1 || encoding == 2)
    {
        big = (encoding == 2);

        if(encoding == 1)
        {
            if(i + 1 < size && data[i] == 0xFF && data[i + 1] == 0xFE)
            {
                big = 0;
                i += 2;
            }
            else if(i + 1 < size && data[i] == 0xFE && data[i + 1] == 0xFF)
            {
                big = 1;
                i += 2;
            }
        }

        while(i + 1 < size && j < max - 1)
        {
            if(data[i] == 0 && data[i + 1] == 0)
            {
                break;
            }

            if(big)
            {
                text[j++] = data[i] == 0 ? data[i + 1] : '?';
            }
            else
            {
                text[j++] = data[i + 1] == 0 ? data[i] : '?';
            }

            i += 2;
        }
    }

    text[j] = '\0';
}

// Display frame data

static void display_frame(char *id, unsigned char *data, unsigned int size, char *title, char *artist, char *album, char *year, char *genre, char *comment)
{
    char text[100];
    unsigned int i = 4;

    if(size == 0)
    {
        return;
    }

    // Read comment frame

    if(strcmp(id, "COMM") == 0)
    {
        if(size < 4)
        {
            return;
        }

        if(data[0] == 1 || data[0] == 2)
        {
            while(i + 1 < size)
            {
                if(data[i] == 0 && data[i + 1] == 0)
                {
                    i += 2;
                    break;
                }

                i += 2;
            }
        }
        else
        {
            while(i < size && data[i] != 0)
            {
                i++;
            }

            if(i < size)
            {
                i++;
            }
        }

        if(i <= size)
        {
            decode_text(data, size, i, data[0], comment, 100);
        }

        return;
    }

    // Decode normal text frames

    decode_text(data, size, 1, data[0], text, 100);

    if(strcmp(id, "TIT2") == 0)
    {
        strcpy(title, text);
    }
    else if(strcmp(id, "TPE1") == 0)
    {
        strcpy(artist, text);
    }
    else if(strcmp(id, "TALB") == 0)
    {
        strcpy(album, text);
    }
    else if(strcmp(id, "TYER") == 0)
    {
        strcpy(year, text);
    }
    else if(strcmp(id, "TCON") == 0)
    {
        strcpy(genre, text);
    }
}

// Read all ID3 frames

int read_frame(ViewInfo *v)
{
    unsigned char frame_header[10];
    unsigned char *data = NULL;

    unsigned int bytes_read = 0;
    unsigned int remaining = 0;
    unsigned int size = 0;

    char title[100] = "";
    char artist[100] = "";
    char album[100] = "";
    char year[100] = "";
    char genre[100] = "";
    char comment[100] = "";

    while(bytes_read < v->tag_size)
    {
        remaining = v->tag_size - bytes_read;

        if(remaining < 10)
        {
            break;
        }

        // Read frame header

        if(fread(frame_header, 1, 10, v->fp) != 10)
        {
            return 0;
        }

        bytes_read += 10;

        // Check padding

        if(frame_header[0] == 0)
        {
            break;
        }

        memcpy(v->frame_id, frame_header, 4);
        v->frame_id[4] = '\0';

        // Read frame size

        size = read_big_endian(&frame_header[4]);
        v->frame_size = size;

        if(size > v->tag_size - bytes_read)
        {
            printf("Invalid frame size\n");
            return 0;
        }

        if(size == 0)
        {
            continue;
        }

        // Allocate memory

        data = malloc(size);

        if(data == NULL)
        {
            printf("Memory allocation failed\n");
            return 0;
        }

        // Read frame data

        if(fread(data, 1, size, v->fp) != size)
        {
            free(data);
            return 0;
        }

        bytes_read += size;

        // Display required frames

        if(!(frame_header[9] & 0xC0))
        {
            display_frame(v->frame_id, data, size, title, artist, album, year, genre, comment);
        }

        free(data);
        data = NULL;
    }

    printf("\nTitle   : %s\n", title);
    printf("Artist  : %s\n", artist);
    printf("Album   : %s\n", album);
    printf("Year    : %s\n", year);
    printf("Genre   : %s\n", genre);
    printf("Comment : %s\n", comment);

    printf("\n-------------------------------------\n");

    return 1;
}

// Complete view operation

int view(char *filename)
{
    ViewInfo v;
    long file_size = 0;

    memset(&v, 0, sizeof(v));

    if(read_and_validate_view(filename, &v) == 0)
    {
        return 0;
    }

    if(open_file_view(&v) == 0)
    {
        return 0;
    }

    if(check_ID3_tag(&v) == 0)
    {
        fclose(v.fp);
        return 0;
    }

    // Read and validate tag size

    v.tag_size = read_syncsafe(&v.header[6]);

    fseek(v.fp, 0, SEEK_END);
    file_size = ftell(v.fp);

    if(file_size < 10 || v.tag_size > file_size - 10)
    {
        printf("Invalid ID3 tag size\n");
        fclose(v.fp);
        return 0;
    }

    printf("\n-------------------------------------\n");
    printf("          MP3 TAG DETAILS\n");
    printf("-------------------------------------\n");

    printf("MP3 Version : V2.%d.%d\n", v.header[3], v.header[4]);
    printf("Tag Size    : %u bytes\n", v.tag_size);

    // Move to first frame

    fseek(v.fp, 10, SEEK_SET);

    if(read_frame(&v) == 0)
    {
        printf("Unable to read MP3 frames\n");
        fclose(v.fp);
        return 0;
    }

    fclose(v.fp);

    return 1;
}
