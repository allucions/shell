#ifndef CONSOLE_H
#define CONSOLE_H

typedef enum {
    MSG_OK = 0,
    MSG_INFO,
    MSG_ERR_INPUT
} MessageType;

typedef struct {
    // placeholder for future use
} ShellContext;

void consoleOutput(MessageType type, const char* msg);

#endif
