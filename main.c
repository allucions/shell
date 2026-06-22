#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

void flushstdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInput(char* buffer) {
    if (fgets(buffer, MAX_INPUT_BUFFER, stdin) == NULL) {
        return 1;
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

int executeCommand(Command* cmd) {
    printf("cmd: %s\n", cmd->name);
    
    for (int i = 0; i < cmd->numArgs; i++) {
        printf("arg%d: %s\n", i, cmd->args[i]);
    }

    return 0;
}

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    int result;
    Command cmd = {0};

    while (1) {
        printf("> ");
        fflush(stdout);
        result = readInput(inputBuffer);

        if (result == 0) {
            cmd = parseInput(inputBuffer);
            if (cmd.name != NULL) { 
                executeCommand(&cmd);
            }
        }
        else if (result == 1) {
            return 1;
        }
        
    }   
}
