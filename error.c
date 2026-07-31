#include <stdio.h>
#include "header.h"


void print_error(const char *msg)
{
    fprintf(stderr, "[ERROR]: %s\n", msg);
}
