#include <stdio.h>
#include <string.h>
#include "header.h"

Status read_and_validate_args(int argc, char *argv[], OperationType *op_type, MP3Info *info)
{
    info->edit_field = FIELD_NONE;

    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
            return e_failure;

        *op_type = OP_VIEW;

        char *dot = strrchr(argv[2], '.');
        if (!dot || strcmp(dot, ".mp3") != 0)
            return e_failure;

        strcpy(info->filename, argv[2]);
        return e_success;
    }

    if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5)
            return e_failure;

        *op_type = OP_EDIT;

        /* Tag selection */
        if (strcmp(argv[2], "-t") == 0)
            info->edit_field = FIELD_TITLE;
        else if (strcmp(argv[2], "-a") == 0)
            info->edit_field = FIELD_ARTIST;
        else if (strcmp(argv[2], "-A") == 0)
            info->edit_field = FIELD_ALBUM;
        else if (strcmp(argv[2], "-y") == 0)
            info->edit_field = FIELD_YEAR;
        else if (strcmp(argv[2], "-comm") == 0)
            info->edit_field = FIELD_COMMENT;
        else if (strcmp(argv[2], "-genre") == 0)
            info->edit_field = FIELD_GENRE;
        else
            return e_failure;

        /* new value */
        strcpy(info->new_value, argv[3]);

        /* validate mp3 filename */
        char *dot = strrchr(argv[4], '.');
        if (!dot || strcmp(dot, ".mp3") != 0)
            return e_failure;

        strcpy(info->filename, argv[4]);
        return e_success;
    }

    return e_failure;
}
