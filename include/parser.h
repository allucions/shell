#ifndef PARSER_H
#define PARSER_H

#include "shell.h"
#include "lexer.h"

typedef enum {
    PARSER_SUCCESS = 0,
    PARSER_ERR_NULLPTR
} ParserResult;

typedef struct {
    Token* argv[MAX_INPUT_ARGS + 1];
    int argc;
} Command;

ParserResult parseTokenStream(TokenStream* ts, Command* out);


#endif
