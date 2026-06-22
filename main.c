#include <stdio.h>
#include <string.h>

#define MAX_INPUT_BUFFER 256

int readInput(char* buffer) {
    if (fgets(buffer, MAX_INPUT_BUFFER, stdin) == NULL) {
        return 1;
    }
    
    char* p;
    p = strchr(buffer, '\n');
    if (p != NULL) {
        *p = '\0';
    }
    return 0;
}

void parseInput(char* buffer) {
    printf("command: %s", buffer);
}

int main(int argc, char* argv[]) {
    char inputBuffer[MAX_INPUT_BUFFER];
    int result;

    while (1) {
        printf("\n> ");
        result = readInput(inputBuffer);

        if (result == 0) {
            parseInput(inputBuffer);
        }
        else if (result == 1) {
            return 1;
        }
    }   
}   
