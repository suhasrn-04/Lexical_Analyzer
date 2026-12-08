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
            if (token.type == UNKNOWN)
            {
                printf("Unknown Token: %s\n", token.lexeme);
            }
            else
            {
                printf("Token: %-15s ---> Type: %d - %s\n", token.lexeme, token.type, getTokenTypeName(token.type));
            }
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

char *getTokenTypeName(TokenType type)
{
    switch (type)
    {
        case KEYWORD:
            return "KEYWORD";

        case OPERATOR:
            return "OPERATOR";

        case SPECIAL_CHARACTER:
            return "SPECIAL_CHARACTER";

        case CONSTANT:
            return "CONSTANT";

        case IDENTIFIER:
            return "IDENTIFIER";

        case UNKNOWN:
            return "UNKNOWN";

        case END_OF_FILE:
            return "END_OF_FILE";

        default:
            return "INVALID";
    }
}