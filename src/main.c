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

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    int result;

    while (1) {
        printf("> ");
        fflush(stdout);
        result = readInput(inputBuffer);

        if (result == 0) {
            Command cmd = {0};
            cmd = tokenizeInput(inputBuffer);
            if (cmd.args[0] != NULL && *(cmd.args[0]) != '\n') { 
                executeCommand(&cmd);
            }
            destroyCommand(&cmd);
        }
        else if (result == 1) {
            return 1;
        }
        
    }   
}
