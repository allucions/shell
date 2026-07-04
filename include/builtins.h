#ifndef BUILTINS_H
#define BUILTINS_H

#include "executor.h"


typedef ExecutorResult (*BuiltinHandler)(Command* cmd);

ExecutorResult dispatchBuiltin(Command* cmd);

#endif
