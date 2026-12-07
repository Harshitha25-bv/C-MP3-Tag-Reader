/*
 Project Name : MP3 Tag Reader and Editor
 Name         : Harshitha Bharadwaj
 Date         : 06/12/2026
 Description  : This project is used to read and edit MP3 file metadata such as Title, Artist, Album, Year, Genre and Comment using ID3v2.3 tags. 
                It allows the user to view existing tags and modify the required details through command-line arguments.
 */
#include <stdio.h>
#include <string.h>
#include "view.h"
#include "edit.h"

void print_help(void)
{
    printf("\nMP3 TAG READER AND EDITOR\n");
    printf("\nUsage:\n");
    printf("./a.out -v <mp3_file>\n");
    printf("./a.out -e <mp3_file> <option> <new_value>\n");
    printf("./a.out -h\n");

    printf("\nEdit Options:\n");
    printf("-t : Edit Title\n");
    printf("-a : Edit Artist\n");
    printf("-A : Edit Album\n");
    printf("-y : Edit Year\n");
    printf("-g : Edit Genre\n");
    printf("-c : Edit Comment\n");
    printf("-h : Display Help\n");
}

int main(int argc, char *argv[])
{
    // Check command line arguments

    if(argc < 2)
    {
        print_help();
        return 1;
    }

    // View operation

    if(strcmp(argv[1], "-v") == 0)
    {
        if(argc != 3)
        {
            printf("Invalid arguments for view\n");
            printf("Usage: ./a.out -v <mp3_file>\n");
            return 1;
        }

        if(view(argv[2]) == 0)
        {
            return 1;
        }
    }

    // Edit operation

    else if(strcmp(argv[1], "-e") == 0)
    {
        if(argc != 5)
        {
            printf("Invalid arguments for edit\n");
            printf("Usage: ./a.out -e <mp3_file> <option> <value>\n");
            return 1;
        }

        if(edit(argv[2], argv[3], argv[4]) == 0)
        {
            return 1;
        }
    }

    // Help operation

    else if(strcmp(argv[1], "-h") == 0)
    {
        if(argc != 2)
        {
            printf("Invalid arguments for help\n");
            return 1;
        }

        print_help();
    }

    // Invalid operation

    else
    {
        printf("Invalid option\n");
        print_help();
        return 1;
    }

    return 0;
}
