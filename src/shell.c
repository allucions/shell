#include <stdlib.h>
#include "shell.h"

ShellContext* createShellContext() {
    ShellContext* ctx = malloc(sizeof(ShellContext));

    if (ctx == NULL) return NULL;

    return ctx;
}

void destroyShellContext(ShellContext* ctx) {
    if (ctx == NULL) return;

    free(ctx);
}
