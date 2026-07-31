#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

static unsigned int read_header_size(FILE *fp, int *is_synchsafe)
{
    unsigned char b[4];
    fread(b, 1, 4, fp);

    if (b[0] < 0x80 && b[1] < 0x80 && b[2] < 0x80 && b[3] < 0x80)
    {
        *is_synchsafe = 1;   // synchsafe
        return (b[0] << 21) | (b[1] << 14) | (b[2] << 7) | b[3];
    }
    else
    {
        *is_synchsafe = 0;   // normal BE
        return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
    }
}

static void write_header_size(FILE *fp, unsigned int v, int synchsafe)
{
    unsigned char b[4];

    if (synchsafe)
    {
        b[0] = (v >> 21) & 0x7F;
        b[1] = (v >> 14) & 0x7F;
        b[2] = (v >> 7)  & 0x7F;
        b[3] = v & 0x7F;
    }
    else
    {
        b[0] = (v >> 24) & 0xFF;
        b[1] = (v >> 16) & 0xFF;
        b[2] = (v >> 8)  & 0xFF;
        b[3] = v & 0xFF;
    }

    fwrite(b, 1, 4, fp);
}

static unsigned int read_be_int(FILE *fp)
{
    unsigned char b[4];
    fread(b, 1, 4, fp);
    return (b[0] << 24) | (b[1] << 16) | (b[2] << 8) | b[3];
}

static void write_be_int(FILE *fp, unsigned int v)
{
    unsigned char b[4];
    b[0] = (v >> 24) & 0xFF;
    b[1] = (v >> 16) & 0xFF;
    b[2] = (v >> 8)  & 0xFF;
    b[3] = v & 0xFF;
    fwrite(b, 1, 4, fp);
}

static Status edit_frame(const char *input, const char *output,
                         const char *frame_id, const char *new_text)
{
    FILE *in = fopen(input, "rb");
    if (!in) return e_failure;

    FILE *out = fopen(output, "wb");
    if (!out) { fclose(in); return e_failure; }

    unsigned char header[10];
    fread(header, 1, 10, in);

    fseek(in, 6, SEEK_SET);
    int header_synchsafe = 0;
    unsigned int old_tag_size = read_header_size(in, &header_synchsafe);
    long tag_end = 10 + old_tag_size;

    fseek(in, 10, SEEK_SET);

    unsigned int new_tag_size = old_tag_size;
    int found = 0;

    while (ftell(in) < tag_end)
    {
        char fid[5] = {0};
        fread(fid, 1, 4, in);

        if (fid[0] == 0) break;   // padding

        unsigned int size = read_be_int(in);   // big endian frames
        unsigned char flags[2];
        unsigned char encoding;

        fread(flags, 1, 2, in);
        fread(&encoding, 1, 1, in);

        unsigned int old_text_len = size - 1;

        if (!found && strcmp(fid, frame_id) == 0)
        {
            found = 1;
            unsigned int new_frame_size = 1 + strlen(new_text);  // encoding + text
            new_tag_size += ((int)new_frame_size - (int)size);
        }

        fseek(in, old_text_len, SEEK_CUR);
    }

    fwrite(header, 1, 6, out);              // Write ID3 + version + flags
    write_header_size(out, new_tag_size, header_synchsafe);

    fseek(in, 10, SEEK_SET);                // Reset input

    while (ftell(in) < tag_end)
    {
        char fid[5] = {0};
        fread(fid, 1, 4, in);

        if (fid[0] == 0) break;

        unsigned int size = read_be_int(in);
        unsigned char flags[2];
        unsigned char encoding;

        fread(flags, 1, 2, in);
        fread(&encoding, 1, 1, in);

        unsigned int old_text_len = size - 1;

        fwrite(fid, 1, 4, out);   // Write frame ID

        if (strcmp(fid, frame_id) == 0)
        {
            unsigned int new_frame_size = 1 + strlen(new_text);

            write_be_int(out, new_frame_size);
            fwrite(flags, 1, 2, out);
            fputc(0, out);                            // encoding
            fwrite(new_text, 1, strlen(new_text), out);

            fseek(in, old_text_len, SEEK_CUR);
        }
        else
        {
            write_be_int(out, size);
            fwrite(flags, 1, 2, out);
            fwrite(&encoding, 1, 1, out);

            unsigned char *buf = malloc(old_text_len);
            fread(buf, 1, old_text_len, in);
            fwrite(buf, 1, old_text_len, out);
            free(buf);
        }
    }

    // Copy rest (audio) 
    int ch;
    while ((ch = fgetc(in)) != EOF)
        fputc(ch, out);

    fclose(in);
    fclose(out);

    return found ? e_success : e_failure;
}

Status edit_operation(MP3Info *info)
{
    char outname[512];
    snprintf(outname, sizeof(outname), "%s.new.mp3", info->filename);

    switch (info->edit_field)
    {
        case FIELD_TITLE:   
        return edit_frame(info->filename, outname, "TIT2", info->new_value);
        case FIELD_ARTIST:  
        return edit_frame(info->filename, outname, "TPE1", info->new_value);
        case FIELD_ALBUM:   
        return edit_frame(info->filename, outname, "TALB", info->new_value);
        case FIELD_YEAR:    
        return edit_frame(info->filename, outname, "TYER", info->new_value);
        case FIELD_COMMENT: 
        return edit_frame(info->filename, outname, "COMM", info->new_value);
        case FIELD_GENRE:   
        return edit_frame(info->filename, outname, "TCON", info->new_value);
        default:            
        return e_failure;
    }
}
