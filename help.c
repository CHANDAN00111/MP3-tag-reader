#include <stdio.h>
#include "header.h"

void print_help()
{
    printf("\n================= MP3 TAG READER/EDITOR HELP =================\n");
    printf("Usage:\n");
    printf(" ./a.out -v <file.mp3>\n");
    printf("      View all ID3v2.3 tags in the MP3 file.\n\n");

    printf("  ./a.out -e -t \"New Title\" <file.mp3>\n");
    printf("      Edit Title tag.\n\n");

    printf("  ./a.out -e -a \"New Artist\" <file.mp3>\n");
    printf("      Edit Artist tag.\n\n");

    printf("  ./a.out -e -A \"New Album\" <file.mp3>\n");
    printf("      Edit Album tag.\n\n");

    printf("  ./a.out -e -y \"2024\" <file.mp3>\n");
    printf("      Edit Year tag.\n\n");
   
    printf("  ./a.out -e -comm \"Your comment\" <file.mp3>\n");
    printf("      Edit comment tag.\n\n");

    printf("  ./a.out -e -genre \"Your genre\" <file.mp3>\n");
    printf("      Edit genre tag.\n\n");



    printf("Examples:\n");
    printf("  ./a.out -v song.mp3\n");
    printf("  ./a.out -e -t \"Hello World\" song.mp3\n");
    printf("  ./a.out -e -a \"Unknown Artist\" song.mp3\n");

    printf("==============================================================\n\n");
}
