#include <stdio.h>
#include "parser.h"

ParserResult parseTokenStream(TokenStream* ts, Command* out) {
    if (ts == NULL || out == NULL) return PARSER_ERR_NULLPTR;
    
    for (int i = 0; i < ts->numTokens; i++) {
        out->argv[i] = (ts->tokens) + i;
    }
    
    out->argv[ts->numTokens] = NULL;
    out->argc = ts->numTokens;

    return PARSER_SUCCESS;
}
