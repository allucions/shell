#ifndef LEXER_H
#define LEXER_H 

#include "shell.h"
#include "stdio.h"

typedef enum {
    TOKEN_TEXT,
    TOKEN_REDIRECT_OUT,
    TOKEN_REDIRECT_APPEND,
    TOKEN_REDIRECT_IN
} TokenClassifier;

typedef struct Token {
    TokenClassifier type;
    const char* text;
    char* rawPosition;
    size_t length;
} Token;

typedef struct TokenStream { 
    Token tokens[MAX_INPUT_ARGS]; 
    int numTokens; 
} TokenStream;

ShellResult tokenizeInput(TokenStream* ts, char* buffer);
void destroyTokenStream(TokenStream* ts);

#endif
