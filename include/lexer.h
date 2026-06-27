#ifndef LEXER_H 
#define LEXER_H 

#include "shell.h"

typedef struct Command { 
    char* args[MAX_INPUT_ARGS]; 
    int numArgs; 
} Command;

Command tokenizeInput(char* buffer);
void destroyCommand(Command* cmd); 

#endif
