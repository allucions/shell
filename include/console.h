#ifndef CONSOLE_H
#define CONSOLE_H

typedef enum {
    MSG_OK = 0,
    MSG_INFO,
    MSG_ERROR,
    MSG_ERR_INPUT,
    MSG_ERR_EXEC
} MessageType;

void consoleOutput(MessageType type, const char* msg);

#endif
