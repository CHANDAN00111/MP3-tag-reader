#include <stdio.h>
#include <string.h>
#include "header.h"

/*static unsigned int read_tag_size(FILE *fp)
{
    unsigned char b[4];
    fread(b, 1, 4, fp);

    if (b[0] < 0x80 && b[1] < 0x80 && b[2] < 0x80 && b[3] < 0x80)
        return (b[0] << 21) | (b[1] << 14) | (b[2] << 7) | b[3];
    else
        return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}*/

static unsigned int read_be_int(FILE *fp)
{
    unsigned char b[4];
    fread(b, 1, 4, fp);
    return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

static void read_text_frame(FILE *fp, unsigned int size, char *output)
{
    if (size < 1)
    {
        output[0] = '\0';
        return;
    }


    // Read remaining bytes as plain ASCII
    fread(output, 1, size -1 , fp);
    output[size - 1] = '\0';
}

Status view_operation(MP3Info *info)
{
    FILE *fp = fopen(info->filename, "rb");
    if (!fp)
        return e_failure;

    char header[10];
    fread(header, 1, 10, fp);

// tag size is in header[6..9]
unsigned char *b = (unsigned char *)&header[6];

unsigned int tag_size;
if (b[0] < 0x80 && b[1] < 0x80 && b[2] < 0x80 && b[3] < 0x80)
{
    tag_size = (b[0] << 21) | (b[1] << 14) | (b[2] << 7) | b[3];
}
else
{
    tag_size = (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

printf("\n===== MP3 TAG INFORMATION =====\n");

    char frame_id[5] = {0};

    while (ftell(fp) < tag_size + 10)
    {
        if (fread(frame_id, 1, 4, fp) != 4)
            break;

        if (frame_id[0] == 0 && frame_id[1] == 0 && frame_id[2] == 0 && frame_id[3] == 0)
            break;

        unsigned int size = read_be_int(fp);
        //skip flag by 3 bytes bro
        fseek(fp, 3, SEEK_CUR);

        if (strcmp(frame_id, "TIT2") == 0)
        {
            read_text_frame(fp, size, info->title);
            printf("Title   : %s\n", info->title);
        }
        else if (strcmp(frame_id, "TPE1") == 0)
        {
            read_text_frame(fp, size, info->artist);
            printf("Artist  : %s\n", info->artist);
        }
        else if (strcmp(frame_id, "TALB") == 0)
        {
            read_text_frame(fp, size, info->album);
            printf("Album   : %s\n", info->album);
        }
        else if (strcmp(frame_id, "TYER") == 0)
        {
            read_text_frame(fp, size, info->year);
            printf("Year    : %s\n", info->year);
        }

else if (strcmp(frame_id, "COMM") == 0)
{
    read_text_frame(fp, size, info->comment);
    printf("Comment : %s\n", info->comment);
}
else if (strcmp(frame_id, "TCON") == 0)
{
    read_text_frame(fp, size, info->genre);
    printf("Genre   : %s\n", info->genre);
}




        else
        {
            fseek(fp, size, SEEK_CUR);
        }
    }

    printf("===============================\n");

    fclose(fp);
    return e_success;
}
