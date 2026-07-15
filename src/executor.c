#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <ctype.h>
#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include "shell.h"

int strContainsExtension(const char* str, size_t strLen, const char* ext) {
    size_t extLen = strlen(ext);
    if (strLen < extLen) return 0;

    for (int i = strLen - 1; i >= 0; i--) {
        char c = tolower((unsigned char)str[i]);
        if (c != ext[extLen - 1]) return 0;
        extLen--;
        if (extLen <= 0) break;
    }

    return 1;
}

ShellResult resolveExecutable(const char* execName, int execLen, char* pathOut) {
    char envBuffer[MAX_PATH_ENV_BUFFER];
    DWORD ret = GetEnvironmentVariableA("PATH", envBuffer, sizeof(envBuffer));
    if (ret == 0 || ret >= MAX_PATH_ENV_BUFFER) return EXEC_ERR_OVERFLOW;

    const char EXT[] = ".exe";
    char* token = strtok(envBuffer, ";");
    char currentFilePath[MAX_FILE_PATH];

    while (token != NULL) {
        strcpy(currentFilePath, token);
        size_t length = strlen(currentFilePath);
        if (currentFilePath[length - 1] != '\\') {
            if (length >= MAX_FILE_PATH - 1) {
                goto next_token;
            }
            currentFilePath[length] = '\\';
            currentFilePath[length + 1] = '\0';
            length += 1;
        }

        // plus 4 for size of .exe
        if (length + execLen + 4 >= MAX_FILE_PATH - 1) {
            goto next_token;
        }

        strcat(currentFilePath, execName);

        // check if execName alr contains an extension
        if (strContainsExtension(execName, execLen, EXT) == 0) {
            strcat(currentFilePath, EXT);
        }

        // DEBUG_PRINT("%s\n", currentFilePath);

        DWORD attr = GetFileAttributesA(currentFilePath);
        // check if file path of executable exists
        if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
            DEBUG_PRINT("External hit: %s\n", currentFilePath);
            strcpy(pathOut, currentFilePath);
            return RESULT_OK;
        }

        next_token:
        token = strtok(NULL, ";");
    }

    return EXEC_ERR_EXT_MISMATCH;
}

int argContainsPath(const char* argv) {
    char *p = strchr(argv, '\\');
    char *q = strchr(argv, '/');

    if (p == NULL && q == NULL) {
        return 0;
    }

    return 1;
}

ShellResult executeExternal(ShellContext* shell, ExecutionContext* exec, Command* cmd) {
    (void)shell;

    char filePath[MAX_FILE_PATH];

    if (argContainsPath(cmd->argv[0]->text) == 1) {
        if (cmd->argv[0]->length >= MAX_FILE_PATH) return EXEC_ERR_OVERFLOW;
        strcpy(filePath, cmd->argv[0]->text);
    } else {
        ShellResult result = resolveExecutable(cmd->argv[0]->text, cmd->argv[0]->length, filePath);
        if (result != RESULT_OK) {
            return result;
        }
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags |= STARTF_USESTDHANDLES;
    si.hStdInput = exec->hInput;
    si.hStdOutput = exec->hOutput;
    si.hStdError = shell->consoleErr;
    memset(&pi, 0, sizeof(pi));

    if (!CreateProcessA(filePath, cmd->rawBuffer, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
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

ShellResult createExecutionContext(const Command* cmd, ExecutionContext* exec) {
    HANDLE hFile = NULL;
    SECURITY_ATTRIBUTES sa;
    sa.nLength = sizeof(SECURITY_ATTRIBUTES);
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = TRUE;

    DWORD ret;
    if (cmd->stdoutTarget != NULL) {
        if (cmd->appendStdout == 0) {
            hFile = CreateFileA(
                cmd->stdoutTarget->text,
                GENERIC_WRITE,
                FILE_SHARE_READ,
                &sa,
                CREATE_ALWAYS,
                FILE_ATTRIBUTE_NORMAL,
                NULL
            );
        } else {
            hFile = CreateFileA(
                cmd->stdoutTarget->text,
                FILE_APPEND_DATA,
                FILE_SHARE_READ,
                &sa,
                OPEN_ALWAYS,
                FILE_ATTRIBUTE_NORMAL,
                NULL
            );
        }
        if (hFile == INVALID_HANDLE_VALUE) goto error;
        exec->hOutput = hFile;
    }
    if (cmd->stdinTarget != NULL) {
        hFile = CreateFileA(
            cmd->stdinTarget->text,
            GENERIC_READ,
            FILE_SHARE_READ,
            &sa,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        );
        if (hFile == INVALID_HANDLE_VALUE) goto error;
        exec->hInput = hFile;
    }

    return RESULT_OK;

    error:
    ret = GetLastError();
    return EXEC_ERR; // for now
}

void cleanupExecutionContext(ShellContext* shell, ExecutionContext* exec) {
    if (exec->hInput != shell->consoleIn) {
        CloseHandle(exec->hInput);
    }
    if (exec->hOutput != shell->consoleOut) {
        CloseHandle(exec->hOutput);
    }
}

ShellResult executeCommand(ShellContext* shell, Command* cmd) {
    if (cmd->argc == 0) return EXEC_ERR_NO_ARGS;

    for (int i = 0; i < cmd->argc; i++) {
        DEBUG_PRINT("argv%d: %s\n", i, cmd->argv[i]->text);
    }
    
    DEBUG_PRINT("argc: %d\n", cmd->argc);
    if (cmd->stdoutTarget != NULL) {
        DEBUG_PRINT("stdout: %s\n", cmd->stdoutTarget->text);
    }
    if (cmd->stdinTarget != NULL) {
        DEBUG_PRINT("stdin: %s\n", cmd->stdinTarget->text);
    }

    DEBUG_PRINT("raw: %s\n", cmd->rawBuffer);

    ShellResult result;
    ExecutionContext exec = {
        .hInput = shell->consoleIn,
        .hOutput = shell->consoleOut
    };

    result = createExecutionContext(cmd, &exec);
    if (result != RESULT_OK) goto cleanup;

    result = dispatchBuiltin(shell, &exec, cmd);

    if (result != EXEC_BUILTIN_MISMATCH) {
        goto cleanup;
    } else {
        result = executeExternal(shell, &exec, cmd);
    }

    cleanup:
    cleanupExecutionContext(shell, &exec);
    return result;

}


