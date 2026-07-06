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

    result = tokenizeInput(&tokenStream, buffer);
    if (result != RESULT_OK) {
        destroyTokenStream(&tokenStream);
        return result;
    }

    result = parseTokenStream(&tokenStream, &command);
    if (result != RESULT_OK) {
        destroyTokenStream(&tokenStream);
        return result;
    }

    result = executeCommandDebug(ctx, &command);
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
        case EXEC_ERR_UNKNOWN_CMD:
            consoleOutput(MSG_ERR_INPUT, "Command not found");
            break;
        default:
            break;
    }
}

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    ShellResult result;
    ShellContext ctx = {};

    while (1) {
        printf("> ");
        fflush(stdout);
        result = readInput(inputBuffer);

        if (result == ERR_STDIN) return 1;
        if (*inputBuffer == '\0') continue;

        result = runCommandPipeline(&ctx, inputBuffer);
        if (result != RESULT_OK) {
            printError(result);
        }
    }   
}
