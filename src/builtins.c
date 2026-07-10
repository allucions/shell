#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "builtins.h"
#include "shell.h"

typedef struct {
    const char* name;
    const char* help;
    BuiltinHandler handler;
} BuiltinEntry;

ShellResult builtinEcho(ShellContext* ctx, Command *cmd);
ShellResult builtinPwd(ShellContext* ctx, Command* cmd);
ShellResult builtinCd(ShellContext* ctx, Command* cmd);
ShellResult builtinExit(ShellContext* ctx, Command* cmd);
ShellResult builtinHelp(ShellContext* ctx, Command* cmd);

static const BuiltinEntry builtinTable[] = {
    {"echo", "Prints text directly to the terminal screen.", builtinEcho},
    {"pwd", "Displays the absolute path of the current working directory.", builtinPwd},
    {"q", "Exits the shell.", builtinExit},
    {"cd", "Changes the current directory of the shell.", builtinCd},
    {"help", "Displays the list of internal commands.", builtinHelp}
};

static const size_t NUM_BUILTINS = sizeof(builtinTable) / sizeof(BuiltinEntry);

ShellResult builtinEcho(ShellContext* ctx, Command *cmd) {
    (void)ctx;
    for (int i = 1; i < (cmd->argc) - 1; i++) {
        printf("%s ", cmd->argv[i]->text);
    }

    printf("%s\n", cmd->argv[(cmd->argc) - 1]->text);

    return RESULT_OK;
}

ShellResult builtinPwd(ShellContext* ctx, Command* cmd) {
    (void)ctx;
    (void)cmd;
    char currentDirectory[MAX_PATH];
    DWORD ret = GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
    if (ret == 0) return EXEC_ERR;
    printf("%s\n", currentDirectory);
    return RESULT_OK;
}

ShellResult builtinCd(ShellContext* ctx, Command* cmd) {
    (void)ctx;
    if (cmd->argc != 2) return EXEC_ERR_INVALID_ARGS;

    DWORD ret = SetCurrentDirectoryA(cmd->argv[1]->text);
    if (ret == 0) return EXEC_ERR;

    return RESULT_OK;
}

ShellResult builtinExit(ShellContext* ctx, Command* cmd) {
    (void)cmd;
    ctx->running = 0;
    return RESULT_OK;
}

ShellResult builtinHelp(ShellContext* ctx, Command* cmd) {
    (void)ctx;
    (void)cmd;
    printf("Available commands:\n");
    for (size_t i = 0; i < NUM_BUILTINS; i++) {
        printf("%s \t %s\n", builtinTable[i].name, builtinTable[i].help);
    }

    return RESULT_OK;
}


ShellResult dispatchBuiltin(ShellContext* ctx, Command* cmd) {
    for (size_t i = 0; i < NUM_BUILTINS; i++) {
        if (strcmp(builtinTable[i].name, cmd->argv[0]->text) == 0) {
            DEBUG_PRINT("Executing builtin %s\n", builtinTable[i].name); 
            return builtinTable[i].handler(ctx, cmd);
        }
    }

    return EXEC_BUILTIN_MISMATCH;
}

