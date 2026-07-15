#ifndef BUILTINS_H
#define BUILTINS_H

#include "shell.h"
#include "executor.h"
#include "parser.h"

typedef ShellResult (*BuiltinHandler)(ShellContext* ctx, ExecutionContext* exec, Command* cmd);

ShellResult dispatchBuiltin(ShellContext* ctx, ExecutionContext* exec, Command* cmd);

#endif
