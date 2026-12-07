#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

FILE *fptr_lexer;

static const char *keywords[MAX_KEYWORDS] = {"int", "float", "return", "if", "else", "while", "for", "do", "break", "continue",
                                             "char", "double", "void", "switch", "case", "default", "const", "static", "sizeof", "struct"};

static const char *operators = "+-*/%=!<>|&";
static const char *specialCharacters = ",;{}()[]#.";


Status initializeLexer(const char *filename)
{
    printf("---Validating the Inputs!---\n");

    // Validate filename
    if (filename == NULL)
    {
        printf("Error: Missing input filename\n");
        return failure;
    }

    int len = strlen(filename);

    if (len < 3 || strcmp(filename + len - 2, ".c") != 0)
    {
        printf("Error: Source file must have a .c extension.\n");
        return failure;
    }

    // Open source file
    fptr_lexer = fopen(filename, "r");

    if (fptr_lexer == NULL)
    {
        printf("Error: Unable to open file\n");
        return failure;
    }

    return success;
}


Token getNextToken()
{}


int isKeyword(const char *str)
{
    for (int i = 0; i < MAX_KEYWORDS; i++)
    {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int isIdentifier(const char *str)
{
    if (!(isalpha((unsigned char)str[0]) || str[0] == '_'))
        return 0;

    for (int i = 1; str[i] != '\0'; i++)
    {
        if (!isalnum((unsigned char)str[i]) && str[i] != '_')
            return 0;
    }

    return !isKeyword(str);
}

int isOperator(const char *str)
{
    for (int i = 0; operators[i] != '\0'; i++)
    {
        if (str[0] == operators[i] && str[1] == '\0')
            return 1;
    }

    return 0;
}

int isSpecialCharacter(char ch)
{
    return strchr(specialCharacters, ch) != NULL;
}

int isConstant(const char *str)
{
    int i = 0;
    int dotCount = 0;

    if (str == NULL || str[0] == '\0')
        return 0;

    for (i = 0; str[i] != '\0'; i++)
    {
        if (isdigit((unsigned char)str[i]))
        {
            continue;
        }
        else if (str[i] == '.' && dotCount == 0)
        {
            dotCount++;
        }
        else
        {
            return 0;
        }
    }

    return 1;
}

void categorizeToken(Token *token)
{
    if (isKeyword(token->lexeme))
    {
        token->type = KEYWORD;
    }
    else if (isIdentifier(token->lexeme))
    {
        token->type = IDENTIFIER;
    }
    else if (isOperator(token->lexeme))
    {
        token->type = OPERATOR;
    }
    else if (isConstant(token->lexeme))
    {
        token->type = CONSTANT;
    }
    else if (strlen(token->lexeme) == 1 && isSpecialCharacter(token->lexeme[0]))
    {
        token->type = SPECIAL_CHARACTER;
    }
    else
    {
        token->type = UNKNOWN;
    }
}

void closeLexer()
{
    if (fptr_lexer != NULL)
    {
        fclose(fptr_lexer);
        fptr_lexer = NULL;
    }
}