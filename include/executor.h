#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"
#include "shell.h"

typedef struct {
    HANDLE hInput;
    HANDLE hOutput;
} ExecutionContext;

ShellResult executeCommand(ShellContext* ctx, Command* cmd);

#endif
