#include <stdio.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    Token token;

    /* Validate Command-Line Arguments   */
    if (argc != 2)
    {
        printf("Invalid input!!!\n");
        printf("Use: \n./a.out 'file_name.c' \n");
        return 0;
    }
    return 0;
}

