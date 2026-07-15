#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "shell.h"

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

char* copyToken(char* start, char* end, int* tokenLengthOut) {
    if (start > end) { // empty quote
        char* tokenStr = malloc(sizeof(char) * 1);
        if (tokenStr == NULL) return NULL;
        tokenStr[0] = '\0';
        *tokenLengthOut = 0;
        return tokenStr;
    }

    size_t tokenSize = end - start + 2; // +1 for actual str length, +1 for \0
    char* tokenStr = malloc(sizeof(char) * tokenSize);

    if (tokenStr == NULL) return NULL;

    memcpy(tokenStr, start, tokenSize - 1);
    
    tokenStr[tokenSize - 1] = '\0';
    *tokenLengthOut = tokenSize - 1;
    return tokenStr;
}

TokenClassifier classifyToken(const char* tokenStr) {
    if (strcmp(tokenStr, ">") == 0) {
        DEBUG_PRINT("%s \t: %s\n", tokenStr, "TOKEN_REDIRECT_OUT");
        return TOKEN_REDIRECT_OUT;
    } else if (strcmp(tokenStr, ">>") == 0) {
        DEBUG_PRINT("%s \t: %s\n", tokenStr, "TOKEN_REDIRECT_APPEND");
        return TOKEN_REDIRECT_APPEND;
    } else if (strcmp(tokenStr, "<") == 0) {
        DEBUG_PRINT("%s \t: %s\n", tokenStr, "TOKEN_REDIRECT_IN");
        return TOKEN_REDIRECT_IN;
    }
    DEBUG_PRINT("%s \t: %s\n", tokenStr, "TOKEN_TEXT");
    return TOKEN_TEXT;
}

ShellResult createToken(TokenStream* ts, char* start, char* end) {
    if (ts->numTokens >= MAX_INPUT_ARGS) {
        return LEXER_ERR_MAXARGS;
    }

    int tokenLen = 0;
    char* tokenStr = copyToken(start, end, &tokenLen);
    
    if (tokenStr == NULL) return LEXER_ERR_MALLOC;

    TokenClassifier tokenType = classifyToken(tokenStr);
    ts->tokens[ts->numTokens].type = tokenType;
    ts->tokens[ts->numTokens].text = tokenStr;
    ts->tokens[ts->numTokens].rawPosition = start;
    ts->tokens[ts->numTokens].length = tokenLen;

    ts->numTokens++;

    return RESULT_OK;
}

ShellResult tokenizeInput(TokenStream* ts, char* rawBuffer) {
    if (*rawBuffer == '\0') { // empty string
        return LEXER_EMPTY_STR;
    }
   
    char *current = rawBuffer;
    char *tokenStart = NULL;
    ShellResult result;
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
                    DEBUG_PRINT("token start: %c at %p\n", *tokenStart, tokenStart);
                }
                break;

            case STATE_INTOKEN:
                if (charType == CHAR_SPACE) {
                    // DEBUG_PRINT("token end: %c at %p\n", *(current - 1), current);
                    lexerState = STATE_DEFAULT;
                    result = createToken(ts, tokenStart, current - 1);
                    if (result) return result;
                } 
                
                break;
            case STATE_INQUOTE:
                if (charType == CHAR_QUOTE) {
                    // DEBUG_PRINT("token end: %c at %p\n", *current, current);
                    lexerState = STATE_DEFAULT; 
                    result = createToken(ts, tokenStart + 1, current - 1);
                    if (result) return result;
                } 

                break;
       }

       
       current++;
    }

    if (lexerState == STATE_INTOKEN) { // reached end of buffer, get last token
        // DEBUG_PRINT("token end: %c at %p\n", *(current - 1), current - 1);
        result = createToken(ts, tokenStart, current - 1);
        if (result) return result;
    } else if (lexerState == STATE_INQUOTE) { // uninterrupted quote
        return LEXER_ERR_QUOTE_MISMATCH;
    }

    return RESULT_OK;
}

void destroyTokenStream(TokenStream* ts) {
    if (ts == NULL) return;

    for (int i = 0; i < ts->numTokens; i++){
        if (ts->tokens[i].text != NULL) {
            // DEBUG_PRINT("deallocating token%d at %p\n", i, &(ts->tokens[i]));
            free((char*)ts->tokens[i].text);
            ts->tokens[i].text = NULL;
        }
        memset(&(ts->tokens[i]), 0, sizeof(Token));
    }
    ts->numTokens = 0;
}
