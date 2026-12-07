#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

#define TEMP_FILE "temp.mp3"

typedef struct
{
    char *file_name;
    FILE *fp;
    unsigned char header[10];
    char frame_id[5];
    unsigned int tag_size;
    unsigned int frame_size;
} ViewInfo;

typedef struct
{
    char *file_name;
    char *edit_option;
    char *new_value;
    char target_frame[5];
    char frame_id[5];
    unsigned char header[10];
    unsigned char flags[2];
    FILE *fp;
    FILE *fp1;
    unsigned int tag_size;
    unsigned int frame_size;
    unsigned int old_frame_size;
    unsigned int new_frame_size;
    int found;
} EditInfo;

#endif
