#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"

typedef enum {
    EXEC_OK = 0,
    EXEC_BUILTIN_MISMATCH,
    EXEC_ERR,
    EXEC_ERR_NO_ARGS
} ExecutorResult;

ExecutorResult executeCommandDebug(Command* cmd);

#endif
