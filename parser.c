#include "parser.h"


Command parseInput(char* buffer) {
    char* token;
    Command cmd = {0};
    token = strtok(buffer, " ");
   
    if (token == NULL) { // empty string
        cmd.name = NULL;
    }
    else {
        cmd.name = token;
    }

    int numArgs = 0;

    while ((token = strtok(NULL, " ")) != NULL) {
       if (numArgs >= MAX_INPUT_ARGS) {
           break;
       }

       cmd.args[numArgs] = token;
       numArgs++;
    }

    cmd.numArgs = numArgs;
    return cmd;
}


