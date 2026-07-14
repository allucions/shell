#ifndef PARSER_H
#define PARSER_H

#include "shell.h"
#include "lexer.h"

typedef struct {
    Token* argv[MAX_INPUT_ARGS + 1];
    int argc;
    Token* stdinTarget;
    Token* stdoutTarget;
    int appendStdout;
    char* rawBuffer;
} Command;

ShellResult parseTokenStream(TokenStream* ts, Command* out);


#endif
