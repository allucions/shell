#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include "shell.h"

const int WRITE_BUFFER = 1024;

ShellContext* createShellContext() {
    ShellContext* ctx = malloc(sizeof(ShellContext));

    if (ctx == NULL) return NULL;

    ctx->running = 1;
    ctx->consoleIn = GetStdHandle(STD_INPUT_HANDLE);
    ctx->consoleOut = GetStdHandle(STD_OUTPUT_HANDLE);
    ctx->consoleErr = GetStdHandle(STD_ERROR_HANDLE);

    return ctx;
}

ShellResult writeToShell(HANDLE hFile, const char* format, ...) {
    va_list args;
    va_start(args, format);
    char buffer[WRITE_BUFFER];

    int ret = vsnprintf(buffer, sizeof(buffer), format, args);

    va_end(args);

    if (ret < 0 || ret >= WRITE_BUFFER) {
        return EXEC_ERR;
    }

    DWORD bytes;
    BOOL wf = WriteFile(hFile, buffer, ret, &bytes, NULL);

    if (!wf) return EXEC_ERR;

    return RESULT_OK;
}

void destroyShellContext(ShellContext* ctx) {
    if (ctx == NULL) return;

    free(ctx);
}
