#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"
#include "console.h"
#include "shell.h"

ShellResult executeCommandDebug(ShellContext* ctx, Command* cmd);

#endif
