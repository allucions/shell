#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "executor.h"

#define ERR_STDIN 0xE1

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

void printErrorMessage(const char* msg) {
    printf("Error: %s\n", msg);
}

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    int result;
    TokenStream tokenStream = {0};

    while (1) {
        printf("> ");
        fflush(stdout);
        result = readInput(inputBuffer);

        if (result == 0) {
            if (*inputBuffer == '\0') continue;
            result = tokenizeInput(&tokenStream, inputBuffer);
            
            switch (result) {
                case LEXER_SUCCESS:
                    executeCommandDebug(&tokenStream);
                    break; 
                case LEXER_ERR_MAXARGS:
                    printErrorMessage("Maximum arguments reached");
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
