#ifndef SHELL_H
#define SHELL_H

#include <windows.h>

// Shell default configs
#define MAX_INPUT_BUFFER 256
#define MAX_PATH_ENV_BUFFER 4096
#define MAX_FILE_PATH 1024
#define MAX_INPUT_ARGS 16

#ifdef DEBUG
#define DEBUG_PRINT(fmt, ...) printf("[DEBUG] %s:%d: " fmt, __FILE__, __LINE__, ##__VA_ARGS__)
#else
#define DEBUG_PRINT(fmt, ...) do {} while (0)
#endif

typedef enum {
    RESULT_OK = 0,
    ERR_STDIN,
    EXEC_BUILTIN_MISMATCH,
    EXEC_ERR,
    EXEC_ERR_NO_ARGS,
    EXEC_ERR_INVALID_ARGS,
    EXEC_ERR_UNKNOWN_CMD,
    EXEC_ERR_EXT_MISMATCH,
    EXEC_ERR_EXT_ACCESS,
    EXEC_ERR_OVERFLOW,
    LEXER_EMPTY_STR,
    LEXER_ERR_MALLOC,
    LEXER_ERR_MAXARGS,
    LEXER_ERR_QUOTE_MISMATCH,
    PARSER_ERR_NULLPTR,
    PARSER_ERR_EXPECTED_FILENAME,
    PARSER_ERR_REDIRECT_DUP
} ShellResult;

typedef struct {
    int running;
    HANDLE consoleIn;
    HANDLE consoleOut;
    HANDLE consoleErr;
} ShellContext;

ShellContext* createShellContext();
void destroyShellContext(ShellContext* ctx);
ShellResult writeToShell(HANDLE hFile, const char* format, ...);

#endif
