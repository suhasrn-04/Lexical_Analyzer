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
{
    Token token;
    token.lexeme[0] = '\0';
    token.type = UNKNOWN;

    //ch stores the current character read from the file
    int ch, next; // next stores the next character when checking comments

    if (fptr_lexer == NULL)
    {
        printf("No tokens in the files to extract!!!\n");
        token.type = END_OF_FILE;
        return token;
    }

    // Ignore whitespace
    while ((ch = fgetc(fptr_lexer)) != EOF && isspace((unsigned char)ch));

    //to check EOF
    if (ch == EOF)
    {
        token.type = END_OF_FILE;
        return token;
    }

    // Handle comments and division operator
    if (ch == '/')
    {
        next = fgetc(fptr_lexer);

        if (next == '/')
        {
            while ((ch = fgetc(fptr_lexer)) != EOF && ch != '\n');
            return getNextToken();
        }

        if (next == '*')
        {
            int prev = 0;
            while ((ch = fgetc(fptr_lexer)) != EOF)
            {
                if (prev == '*' && ch == '/')
                    break;
                prev = ch;
            }
            return getNextToken();
        }

        //pushes one character back into the input stream
        ungetc(next, fptr_lexer);
    }

    // Handle identifiers(variables) and keywords
    if (isalpha((unsigned char)ch) || ch == '_')
    {
        int i = 0;

        do
        {
            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            ch = fgetc(fptr_lexer);

        } while (ch != EOF && (isalnum((unsigned char)ch) || ch == '_'));

        if (ch != EOF)
        {
            ungetc(ch, fptr_lexer);
        }

        token.lexeme[i] = '\0';
        categorizeToken(&token);
        return token;
    }

    // Handle integer and floating-point constants
    if (isdigit((unsigned char)ch))
    {
        int i = 0;
        int dot = 0;

        do
        {
            if (ch == '.')
            {
                dot = 1;
            }

            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            ch = fgetc(fptr_lexer);

        } while (ch != EOF && (isdigit((unsigned char)ch) || (ch == '.' && !dot)));

        if (ch != EOF)
        {
            ungetc(ch, fptr_lexer);
        }

        token.lexeme[i] = '\0';
        token.type = CONSTANT;
        return token;
    }

    // Handle character and string literals
    if (ch == '\'' || ch == '"')
    {
        int quote = ch; // single quote or double quote
        int i = 0;
        int escaped = 0;

        token.lexeme[i++] = ch;

        while ((ch = fgetc(fptr_lexer)) != EOF)
        {
            if (i < MAX_TOKEN_SIZE - 1)
            {
                token.lexeme[i++] = ch;
            }

            if (ch == quote && !escaped)
            {
                break;
            }

            if (ch == '\\' && !escaped)
            {
                escaped = 1;
            }
            else
            {
                escaped = 0;
            }
        }

        token.lexeme[i] = '\0';
        token.type = CONSTANT;
        return token;
    }

    // Handle operators using longest match
    if (strchr("+-*/%=!<>&|", ch) != NULL)
    {
        int nextCh = fgetc(fptr_lexer);

        char op[3] = {(char)ch, '\0', '\0'};

        if (nextCh != EOF)
        {
            op[1] = nextCh;

            if (isOperator(op))
            {
                strcpy(token.lexeme, op);
                token.type = OPERATOR;
                return token;
            }

            ungetc(nextCh, fptr_lexer);
        }

        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
        token.type = OPERATOR;
        return token;
    }

    // Handle special characters
    if (isSpecialCharacter(ch))
    {
        token.lexeme[0] = ch;
        token.lexeme[1] = '\0';
        token.type = SPECIAL_CHARACTER;
        return token;
    }

    // Handle unknown characters
    token.lexeme[0] = ch;
    token.lexeme[1] = '\0';
    token.type = UNKNOWN;

    return token;
}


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