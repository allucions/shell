#include <errhandlingapi.h>
#include <stdio.h>
#include "console.h"

void consoleOutput(MessageType type, const char* msg) {
    switch (type) {
        case MSG_OK:
            printf("Success: %s\n", msg);
            break;
        case MSG_ERROR:
            printf("Error: %s\n", msg);
            break;
        case MSG_ERR_INPUT:
            printf("Input error: %s\n", msg);
            break;
        default:
            printf("%s\n", msg);
    }
}









