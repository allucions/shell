#ifndef LEXER_H 
#define LEXER_H 

#include "shell.h"

typedef enum {
    LEXER_SUCCESS = 0,
    LEXER_EMPTY_STR,
    LEXER_ERR_MALLOC,
    LEXER_ERR_MAXARGS,
    LEXER_ERR_QUOTE_MISMATCH
} LexerResult;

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

LexerResult tokenizeInput(TokenStream* ts, char* buffer);
void destroyTokenStream(TokenStream* ts); 

#endif
