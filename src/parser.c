#include <stdio.h>
#include "lexer.h"
#include "parser.h"

ShellResult parseTokenStream(TokenStream* ts, Command* out) {
    if (ts == NULL || out == NULL) return PARSER_ERR_NULLPTR;
    
    int tokenIdx = 0;
    int argvIdx = 0;
    Token* tokenPtr = ts->tokens;

    while (tokenIdx < ts->numTokens) {
        if (tokenPtr[tokenIdx].type == TOKEN_REDIRECT_OUT || tokenPtr[tokenIdx].type == TOKEN_REDIRECT_IN || tokenPtr[tokenIdx].type == TOKEN_REDIRECT_APPEND) {
            if (tokenIdx + 1 >= ts->numTokens || tokenPtr[tokenIdx  + 1].type != TOKEN_TEXT) {
                return PARSER_ERR_EXPECTED_FILENAME;
            }

            Token* target = &tokenPtr[tokenIdx + 1];
            switch (tokenPtr[tokenIdx].type) {
                case TOKEN_REDIRECT_OUT:
                    if (out->stdoutTarget != NULL) return PARSER_ERR_REDIRECT_DUP;
                    out->stdoutTarget = target;
                    break;
                case TOKEN_REDIRECT_IN:
                    if (out->stdinTarget != NULL) return PARSER_ERR_REDIRECT_DUP;
                    out->stdinTarget = target;
                    break;
                case TOKEN_REDIRECT_APPEND:
                    if (out->stdoutTarget != NULL) return PARSER_ERR_REDIRECT_DUP;
                    out->stdoutTarget = target;
                    out->appendStdout = 1;
                    break;
                default:
                    break;
            }

            *(tokenPtr[tokenIdx].rawPosition) = '\0'; // truncate raw buffer
            tokenIdx += 2;
            continue;
        } else if (tokenPtr[tokenIdx].type == TOKEN_TEXT) {
            out->argv[argvIdx] = tokenPtr + tokenIdx;
            argvIdx++;
        }

        tokenIdx++;
    }
    
    out->argv[argvIdx] = NULL;
    out->argc = argvIdx;

    return RESULT_OK;
}
