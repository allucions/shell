#ifndef BUILTINS_H
#define BUILTINS_H

#include "shell.h"
#include "parser.h"

typedef ShellResult (*BuiltinHandler)(ShellContext* ctx, Command* cmd);

ShellResult dispatchBuiltin(ShellContext* ctx, Command* cmd);

#endif
