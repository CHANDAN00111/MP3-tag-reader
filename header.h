#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>

typedef enum
{
    e_failure,
    e_success
} Status;

typedef enum
{
    OP_VIEW,
    OP_EDIT
} OperationType;

typedef enum
{
    FIELD_NONE,
    FIELD_TITLE,
    FIELD_ARTIST,
    FIELD_ALBUM,
    FIELD_YEAR,
    FIELD_COMMENT,
    FIELD_GENRE
} EditField;

typedef struct
{
    char filename[200];

    // For editing
    EditField edit_field;
    char new_value[200];

    // For viewing
    char title[200];
    char artist[200];
    char album[200];
    char year[20];
    char comment[300];
    char genre[50];

} MP3Info;

Status read_and_validate_args(int argc, char *argv[], OperationType *op_type, MP3Info *info);
Status view_operation(MP3Info *info);
Status edit_operation(MP3Info *info);
void print_error(const char *msg);
void print_help();

#endif
