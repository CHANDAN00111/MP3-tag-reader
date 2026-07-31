#include <stdio.h>
#include <string.h>
#include "header.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        print_help();
        return 0;
    }

    OperationType op_type;
    MP3Info info;

    if (read_and_validate_args(argc, argv, &op_type, &info) == e_failure)
    {
        print_error("Invalid arguments");
        print_help();
        return 1;
    }

    if (op_type == OP_VIEW)
    {
        if (view_operation(&info) == e_failure)
        {
            print_error("View operation failed");
            return 1;
        }
    }
    else if (op_type == OP_EDIT)
    {
        if (edit_operation(&info) == e_failure)
        {
            print_error("Edit operation failed");
            return 1;
        }
    }

    return 0;
}
