#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"

typedef enum {
    STATE_DEFAULT,
    STATE_INTOKEN,
    STATE_INQUOTE
} LexerState;

typedef enum {
    CHAR_SPACE,
    CHAR_QUOTE,
    CHAR_NONSPACE
} CharType;

CharType getCharType(char c) {
    if (c == '"') {
        return CHAR_QUOTE;
    }

    if (isspace((unsigned char)c) != 0) {
        return CHAR_SPACE;
    }

    return CHAR_NONSPACE;
}

char* copyToken(char* start, char* end) {
    if (start > end) return NULL; // to handle empty quotes
    size_t tokenSize = end - start + 2; // +1 for actual str length, +1 for \0
    char* tokenStr = malloc(sizeof(char) * tokenSize);

    if (tokenStr == NULL) {
        return NULL;
    }

    memcpy(tokenStr, start, tokenSize - 1);
    
    tokenStr[tokenSize - 1] = '\0';
    return tokenStr;
}

int createToken(Command* cmd, char* start, char* end) {
    char* tokenStr = copyToken(start, end);
    if (tokenStr == NULL) return -1;

    printf("%s\n", tokenStr);
    if (cmd->numArgs < MAX_INPUT_ARGS) {
        cmd->args[cmd->numArgs] = tokenStr;
        cmd->numArgs++;
    } else {
        // return error code here
    }
    return 0;
}

Command tokenizeInput(char* rawBuffer) {
    Command cmd = {0};

    if (*rawBuffer == '\0') { // empty string
        cmd.args[0] = NULL;
        return cmd;
    }
   
    char *current = rawBuffer;
    char *tokenStart = NULL;
    LexerState lexerState = STATE_DEFAULT;
    
    // echo "hello world"

    while (*current != '\0') {
        CharType charType = getCharType(*current); 

        switch (lexerState) {
            case STATE_DEFAULT:
                if (charType == CHAR_NONSPACE || charType == CHAR_QUOTE) {
                    if (charType == CHAR_NONSPACE) {
                        lexerState = STATE_INTOKEN;
                    } else if (charType == CHAR_QUOTE) {
                        lexerState = STATE_INQUOTE;
                    }

                    tokenStart = current;
                    printf("token start: %c at %p\n", *tokenStart, tokenStart);
                }
                break;

            case STATE_INTOKEN:
                if (charType == CHAR_SPACE) {
                    // token has ended
                    printf("token end: %c at %p\n", *(current - 1), current);
                    lexerState = STATE_DEFAULT;
                    createToken(&cmd, tokenStart, current - 1);
                } 
                
                break;
            case STATE_INQUOTE:
                if (charType == CHAR_QUOTE) {
                    printf("token end: %c at %p\n", *current, current);
                    lexerState = STATE_DEFAULT; 
                    createToken(&cmd, tokenStart + 1, current - 1);
                } 

                break;
       }

       
       current++;
    }

    if (lexerState == STATE_INTOKEN) { // reached end of buffer, get last token
        printf("token end: %c at %p\n", *(current - 1), current - 1);
        createToken(&cmd, tokenStart, current - 1);
    }

    return cmd;
}

void destroyCommand(Command* cmd) {
    if (cmd == NULL) return;

    for (int i = 0; i < cmd->numArgs; i++){
        if (cmd->args[i] != NULL) {
            printf("deallocating arg%d at %p\n", i, cmd->args[i]); 
            free(cmd->args[i]); 
        }
    }
}
