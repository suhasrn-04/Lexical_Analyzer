#include <stdio.h>
#include "lexer.h"

int main(int argc, char *argv[])
{
    Token token;

    /* Validate Command-Line Arguments */
    if (argc != 2)
    {
        printf("Invalid input!!!\n");
        printf("Use: \n./a.out 'file_name.c' \n");
        return 0;
    }

    /* Initialize the lexer */
    if (initializeLexer(argv[1]) == success)
    {
        printf("File opened Successfully!!!\n");
        printf("Extracting the tokens one by one!!!\n");

        /* Extract and display tokens */
        while ((token = getNextToken()).type != END_OF_FILE)
        {
            printf("Token: %-15s ---> Type: %d \n", token.lexeme, token.type);
        }

        closeLexer();
    }
    else
    {
        printf("Invalid Input!!!\n");
        printf("File opening Failed!!!\n");
        return 0;
    }

    return 0;
}

