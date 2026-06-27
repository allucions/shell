#include <stdio.h>
#include "lexer.h"

int executeCommand(Command* cmd) {
    printf("cmd: %s\n", cmd->args[0]);
    
    for (int i = 1; i < cmd->numArgs; i++) {
        printf("arg%d: %s\n", i, cmd->args[i]);
    }

    return 0;
}


