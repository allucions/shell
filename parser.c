#include <ctype.h>
#include <stdlib.h>
#include "parser.h"

typedef enum {
    STATE_DEFAULT,
    STATE_INTOKEN,
    STATE_INSPACE,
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

char* createTokenStr(char* start, char* end) {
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
    char* tokenStr = createTokenStr(start, end);
    if (tokenStr == NULL) return -1;

    printf("%s\n", tokenStr);

    cmd->args[cmd->numArgs] = tokenStr;
    cmd->numArgs++;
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
    char *tokenEnd = NULL;
    LexerState lexerState = STATE_DEFAULT;
    
    // echo "hello world"

    while (*current != '\0') {
        // printf("%d\n", getCharType(*current)); 

        CharType charType = getCharType(*current); 

        switch (lexerState) {
            case STATE_INSPACE:
            case STATE_DEFAULT:
                if (charType == CHAR_NONSPACE || charType == CHAR_QUOTE) {
                    if (charType == CHAR_NONSPACE) {
                        lexerState = STATE_INTOKEN;
                    } else if (charType == CHAR_QUOTE) {
                        lexerState = STATE_INQUOTE;
                    }

                    tokenStart = current;
                    tokenEnd = current;
                    printf("token start: %c at %p\n", *tokenStart, tokenStart);
                }
                break;

            case STATE_INTOKEN:
                if (charType == CHAR_SPACE) {
                    // token has ended
                    printf("token end: %c at %p\n", *tokenEnd, tokenEnd);
                    lexerState = STATE_INSPACE;
                    createToken(&cmd, tokenStart, tokenEnd);
                } else { 
                    tokenEnd = current;
                }
                
                break;
            case STATE_INQUOTE:
                if (charType == CHAR_QUOTE) {
                    printf("token end: %c at %p\n", *tokenEnd, tokenEnd);
                    lexerState = STATE_DEFAULT; 
                    createToken(&cmd, tokenStart + 1, tokenEnd);
                } else {
                    tokenEnd = current;
                }

                break;
       }

       
       current++;
    }

    if (lexerState == STATE_INTOKEN) { // reached end of buffer, get last token
        printf("token end: %c at %p\n", *tokenEnd, tokenEnd);
        createToken(&cmd, tokenStart, tokenEnd);
    }

    return cmd;
}


