#include "executor.h"

int executeCommand(Command* cmd) {
    printf("cmd: %s\n", cmd->name);
    
    for (int i = 0; i < cmd->numArgs; i++) {
        printf("arg%d: %s\n", i, cmd->args[i]);
    }

    return 0;
}


