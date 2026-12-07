#ifndef LEXER_H
#define LEXER_H

#include<stdio.h>

/* Maximum number of predefined keywords */
#define MAX_KEYWORDS 20

/* Maximum number of character allowed in a token */
#define MAX_TOKEN_SIZE 100
 
/* Different categories of token */
typedef enum
{
    KEYWORD,
    OPERATOR,
    SPECIAL_CHARACTER,
    CONSTANT,
    IDENTIFIER,
    UNKNOWN,
    END_OF_FILE=-1
} TokenType;

/* Define token structure */
typedef struct
{
    // to store the current extracted token
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

/*file pointer*/
extern FILE *fptr_lexer;

typedef enum
{
    success,
    failure
} Status;

/* Declare lexer functions */

/* initializes the lexer and opens the source file */
Status initializeLexer(const char *filename);

/* identifies the category of a token */
void categorizeToken(Token *token);

/* extracts the next token from the input file */
Token getNextToken();
char *getTokenTypeName(TokenType type);
void closeLexer();

/* checks whether a word is a keyword */
int isKeyword(const char *str);

/* checks whether a word is a valid operators */
int isOperator(const char *str);

/* checks whether a lexeme is a special characters */
int isSpecialCharacter(char ch);

/* checks whether a lexeme is an operator */
int isConstant(const char *str);

/* checks whether a character is a identifiers */
int isIdentifier(const char *str);

#endif