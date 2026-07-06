#include <stdio.h>
#include <string.h>
#include "builtins.h"
#include "shell.h"

typedef struct {
    const char* name;
    BuiltinHandler handler;
} BuiltinEntry;

ShellResult builtinEcho(ShellContext* ctx, Command *cmd) {
    if (cmd->argc == 1) printf("Hello from echo");

    for (int i = 1; i < cmd->argc; i++) {
        printf("%s ", cmd->argv[i]->text);
    }

    printf("\n");

    return RESULT_OK;
}


static const BuiltinEntry builtinTable[] = { 
    {"echo", builtinEcho} 
};

static const size_t NUM_BUILTINS = sizeof(builtinTable) / sizeof(BuiltinEntry);

ShellResult dispatchBuiltin(ShellContext* ctx, Command* cmd) {
    ShellResult result;

    for (size_t i = 0; i < NUM_BUILTINS; i++) {
        if (strcmp(builtinTable[i].name, cmd->argv[0]->text) == 0) {
            DEBUG_PRINT("Executing builtin %s\n", builtinTable[i].name); 
            result = builtinTable[i].handler(ctx, cmd);
            return result;
        }
    }

    return EXEC_BUILTIN_MISMATCH;
}


