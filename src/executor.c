#include <windows.h>
#include <stdlib.h>
#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include "shell.h"

ShellResult executeExternal(ShellContext* ctx, Command* cmd) {
    (void)ctx;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    memset(&pi, 0, sizeof(pi));

    if (!CreateProcessA(NULL, cmd->rawBuffer, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        DWORD retCode = GetLastError();
        switch (retCode) {
            case ERROR_FILE_NOT_FOUND:
            case ERROR_PATH_NOT_FOUND:
                return EXEC_ERR_EXT_MISMATCH;
            case ERROR_ACCESS_DENIED:
                return EXEC_ERR_EXT_ACCESS;
            default:
                return EXEC_ERR;
        }
    }

    DEBUG_PRINT("Executed external %s\n", cmd->argv[0]->text);
    WaitForSingleObject(pi.hProcess, INFINITE);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return RESULT_OK;
}

ShellResult executeCommand(ShellContext* ctx, Command* cmd) {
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
        return executeExternal(ctx, cmd);
    }
}


