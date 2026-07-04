#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "executor.h"
#include "parser.h"

#define ERR_STDIN 0xE

typedef enum {
    MSG_OK = 0,
    MSG_INFO,
    MSG_ERR_INPUT
} MessageType;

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

void consoleOutput(MessageType type, const char* msg) {
    switch (type) {
        case MSG_OK:
            printf("Success: %s\n", msg);
            break;
        case MSG_ERR_INPUT:
            printf("Input error: %s\n", msg);
            break;
        default:
            printf("%s\n", msg);
    }
}

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    int result;
    TokenStream tokenStream = {0};
    Command command = {0};

    while (1) {
        printf("> ");
        fflush(stdout);
        result = readInput(inputBuffer);

        if (result == 0) {
            if (*inputBuffer == '\0') continue;
            result = tokenizeInput(&tokenStream, inputBuffer);
            
            switch (result) {
                case LEXER_SUCCESS:
                    parseTokenStream(&tokenStream, &command);
                    executeCommandDebug(&command);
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
        else if (result == 1) {
            return 1;
        }
        
    }   
}
