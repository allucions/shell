#ifndef PARSER_H
#define PARSER_H

#include <string.h>
#include "shell.h"

typedef struct Command { 
    char* name; 
    char* args[MAX_INPUT_ARGS]; 
    int numArgs; 
} Command;

Command parseInput(char* buffer);

#endif
