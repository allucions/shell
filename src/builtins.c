#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "builtins.h"
#include "shell.h"
#include "executor.h"

typedef struct {
    const char* name;
    const char* help;
    BuiltinHandler handler;
} BuiltinEntry;

ShellResult builtinEcho(ShellContext* shell, ExecutionContext* exec, Command *cmd);
ShellResult builtinPwd(ShellContext* shell, ExecutionContext* exec, Command* cmd);
ShellResult builtinCd(ShellContext* shell, ExecutionContext* exec, Command* cmd);
ShellResult builtinExit(ShellContext* shell, ExecutionContext* exec, Command* cmd);
ShellResult builtinHelp(ShellContext* shell, ExecutionContext* exec, Command* cmd);

static const BuiltinEntry builtinTable[] = {
    {"echo", "Prints text directly to the terminal screen.", builtinEcho},
    {"pwd", "Displays the absolute path of the current working directory.", builtinPwd},
    {"q", "Exits the shell.", builtinExit},
    {"cd", "Changes the current directory of the shell.", builtinCd},
    {"help", "Displays the list of internal commands.", builtinHelp}
};

static const size_t NUM_BUILTINS = sizeof(builtinTable) / sizeof(BuiltinEntry);

ShellResult builtinEcho(ShellContext* shell, ExecutionContext* exec, Command *cmd) {
    (void)shell;
    for (int i = 1; i < (cmd->argc) - 1; i++) {
        writeToShell(exec->hOutput, "%s ", cmd->argv[i]->text);
    }

    writeToShell(exec->hOutput, "%s\n", cmd->argv[cmd->argc - 1]->text);

    return RESULT_OK;
}

ShellResult builtinPwd(ShellContext* shell, ExecutionContext* exec, Command* cmd) {
    (void)shell;
    (void)cmd;
    char currentDirectory[MAX_PATH];
    DWORD ret = GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
    if (ret == 0) return EXEC_ERR;
    writeToShell(exec->hOutput, "%s\n", currentDirectory);
    return RESULT_OK;
}

ShellResult builtinCd(ShellContext* shell, ExecutionContext* exec, Command* cmd) {
    (void)shell;
    (void)exec;
    if (cmd->argc != 2) return EXEC_ERR_INVALID_ARGS;

    DWORD ret = SetCurrentDirectoryA(cmd->argv[1]->text);
    if (ret == 0) return EXEC_ERR;

    return RESULT_OK;
}

ShellResult builtinExit(ShellContext* shell, ExecutionContext* exec, Command* cmd) {
    (void)exec;
    (void)cmd;
    shell->running = 0;
    return RESULT_OK;
}

ShellResult builtinHelp(ShellContext* shell, ExecutionContext* exec, Command* cmd) {
    (void)shell;
    (void)cmd;
    writeToShell(exec->hOutput, "Available commands:\n");
    for (size_t i = 0; i < NUM_BUILTINS; i++) {
        writeToShell(exec->hOutput, "%s \t %s\n", builtinTable[i].name, builtinTable[i].help);
    }

    return RESULT_OK;
}


ShellResult dispatchBuiltin(ShellContext* shell, ExecutionContext* exec, Command* cmd) {
    for (size_t i = 0; i < NUM_BUILTINS; i++) {
        if (strcmp(builtinTable[i].name, cmd->argv[0]->text) == 0) {
            DEBUG_PRINT("Executing builtin %s\n", builtinTable[i].name);
            return builtinTable[i].handler(shell, exec, cmd);
        }
    }

    return EXEC_BUILTIN_MISMATCH;
}
