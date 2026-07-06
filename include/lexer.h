#ifndef LEXER_H 
#define LEXER_H 

#include "shell.h"
#include "stdio.h"

typedef enum {
    TOKEN_TEXT
} TokenType;

typedef struct Token {
    TokenType type;
    const char* text;
    size_t length;
} Token;

typedef struct TokenStream { 
    Token tokens[MAX_INPUT_ARGS]; 
    int numTokens; 
} TokenStream;

ShellResult tokenizeInput(TokenStream* ts, char* buffer);
void destroyTokenStream(TokenStream* ts); 

#endif
