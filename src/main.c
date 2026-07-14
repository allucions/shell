#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "executor.h"
#include "parser.h"
#include "console.h"
#include "shell.h"

void flushstdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

ShellResult readInput(char* buffer) {
    if (fgets(buffer, MAX_INPUT_BUFFER, stdin) == NULL) {
        return ERR_STDIN;
    }     

    char* p;
    p = strchr(buffer, '\n');
    if (p != NULL) {
        *p = '\0';
    } else {
        flushstdin();
    }   

    return 0;
}

ShellResult runCommandPipeline(ShellContext* ctx, char* buffer) {
    ShellResult result;
    TokenStream tokenStream = {0};
    Command command = {0};

    command.rawBuffer = buffer;
    result = tokenizeInput(&tokenStream, buffer);
    if (result != RESULT_OK) {
        goto cleanup;
    }

    result = parseTokenStream(&tokenStream, &command);
    if (result != RESULT_OK) {
        goto cleanup;
    }

    result = executeCommand(ctx, &command);

    cleanup:
    destroyTokenStream(&tokenStream);
    return result;
}

void printError(ShellResult result) {
    switch (result) {
        case LEXER_ERR_MAXARGS:
            consoleOutput(MSG_ERR_INPUT, "Maximum arguments reached");
            break;
        case LEXER_ERR_QUOTE_MISMATCH:
            consoleOutput(MSG_ERR_INPUT, "Uninterrupted quote");
            break;
        case EXEC_ERR_EXT_MISMATCH:
            consoleOutput(MSG_ERR_INPUT, "Command or executable not found");
            break;
        case PARSER_ERR_EXPECTED_FILENAME:
            consoleOutput(MSG_ERR_INPUT, "Expected filename for redirection");
            break;
        case PARSER_ERR_REDIRECT_DUP:
            consoleOutput(MSG_ERR_INPUT, "Duplicated redirection");
            break;
        case EXEC_ERR_INVALID_ARGS:
            consoleOutput(MSG_ERR_INPUT, "Invalid arguments");
            break;
        case EXEC_ERR_EXT_ACCESS:
            consoleOutput(MSG_ERROR, "Access denied");
            break;
        case EXEC_ERR:
            consoleOutput(MSG_ERROR, "Failed to execute command");
            break;
        default:
            break;
    }
}

void promptInput(ShellContext* ctx) {
    (void)ctx;
    printf("$ ");
    fflush(stdout);
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    char inputBuffer[MAX_INPUT_BUFFER];
    ShellResult result;
    ShellContext* ctx = createShellContext();

    if (ctx == NULL) {
        consoleOutput(MSG_ERROR, "Failed to create shellContext");
        return 1;
    }
    DEBUG_PRINT("Created shellContext at %p\n", ctx);

    while (ctx->running) {
        promptInput(ctx);
        result = readInput(inputBuffer);

        if (result == ERR_STDIN) return 1;
        if (*inputBuffer == '\0') continue;

        result = runCommandPipeline(ctx, inputBuffer);
        if (result != RESULT_OK) {
            printError(result);
        }
    }   

    consoleOutput(MSG_INFO, "Exiting...");
    destroyShellContext(ctx);
    return 0;
}
