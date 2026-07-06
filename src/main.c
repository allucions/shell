#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "executor.h"
#include "parser.h"
#include "console.h"

#define ERR_STDIN 0xE

void flushstdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInput(char* buffer) {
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

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    int result;
    ShellContext ctx = {0};
    TokenStream tokenStream = {0};

    while (1) {
        Command command = {0};
        printf("> ");
        fflush(stdout);
        result = readInput(inputBuffer);

        if (result == ERR_STDIN) return 1;
        if (*inputBuffer == '\0') continue;

        result = tokenizeInput(&tokenStream, inputBuffer);

        switch (result) {
            case LEXER_SUCCESS:
                parseTokenStream(&tokenStream, &command);
                executeCommandDebug(&ctx, &command);
                break; 
            case LEXER_ERR_MAXARGS:
                consoleOutput(MSG_ERR_INPUT, "Maximum arguments reached");
                break;
            case LEXER_ERR_QUOTE_MISMATCH:
                consoleOutput(MSG_ERR_INPUT, "Uninterrupted quote");
                break;
            default:
                break;
        }

        destroyTokenStream(&tokenStream);
    
    }   
}
