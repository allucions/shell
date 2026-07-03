#include <stdio.h>
#include "lexer.h"

int executeCommandDebug(TokenStream* ts) {
    for (int i = 0; i < ts->numTokens; i++) {
        printf("token%d: %s\n", i, ts->tokens[i].text);
    }

    return 0;
}


