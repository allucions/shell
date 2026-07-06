#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include "shell.h"

ShellResult executeCommandDebug(ShellContext* ctx, Command* cmd) {
    if (cmd->argc == 0) return EXEC_ERR_NO_ARGS;

    for (int i = 0; i < cmd->argc; i++) {
        DEBUG_PRINT("argv%d: %s\n", i, cmd->argv[i]->text);
    }
    
    DEBUG_PRINT("argc: %d\n", cmd->argc);

    ShellResult result;
    result = dispatchBuiltin(ctx, cmd);

    if (result != EXEC_BUILTIN_MISMATCH) {
        return result;
    } else {
        // handle external command execution
    }


    return EXEC_ERR_UNKNOWN_CMD;
}


