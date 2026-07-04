#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "parser.h"
#include "executor.h"
#include "builtins.h"


ExecutorResult executeCommandDebug(Command* cmd) {
    if (cmd->argc == 0) return EXEC_ERR_NO_ARGS;

    for (int i = 0; i < cmd->argc; i++) {
        DEBUG_PRINT("argv%d: %s\n", i, cmd->argv[i]->text);
    }
    
    DEBUG_PRINT("argc: %d\n", cmd->argc);

    ExecutorResult result;
    result = dispatchBuiltin(cmd);


    return result;
}


