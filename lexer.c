#include "lexer.h"
#include <string.h>


bool tokenTypeIsUnknown(TokenType type) { return type == UNKNOWN; }
bool tokenTypeIsKeyword(TokenType type) { return 10 <= type < 50; }
bool tokenTypeIsOperator(TokenType type) { return 50 <= type < 70; }
bool tokenTypeIsDelimiter(TokenType type) { return 70 <= type < 80; }
bool tokenTypeIsLiteral(TokenType type) { return 80 <= type < 90; }
bool tokenTypeIsSpecial(TokenType type) { return 90 <= type < 100; }

bool tokenSliceCompareStr(const char * string, int len, TokenSlice slice) {
    if (len != slice.len) return false;
    for (size_t index; index < len; ++index)
        if (string[index] != slice.value[index]) return false;
    return true;
}

bool rawToBool(TokenSlice raw) { return raw.value[0] == 't'; }

int64_t rawToInt(TokenSlice raw) {
    //TODO
}

void tokenSetValue(Token *token) {
    if (token->type == BOOL_LITERAL) token->value.bool_value = rawToBool(token->raw);
    else if (token->type == INT_LITERAL) token->value.int_value = 0; // TODO
    // TODO
}

TokenSlice tokenSliceCreate(const char *value, size_t len) {
    TokenSlice tokenSlice;
    tokenSlice.value = value;
    tokenSlice.len = len;
    return tokenSlice;
}

struct Lexer {
    char *buffer;
    const char *current;
    size_t current_len;
    int64_t line, column;
};

Lexer lexerCreate(char *buffer) {
    Lexer lexer;
    lexer.buffer = buffer;
    lexer.current = &buffer[0];
    lexer.current_len = 0;
    lexer.line = 1;
    lexer.column = 0;
    return lexer;
}

void lexerNewLine(Lexer *lexer) {
    ++lexer->line;
    lexer->column = 0;
}

void lexerStep(Lexer *lexer, int size){
    for (int count = 0; count < size; ++count) {
        ++lexer->current_len;
        if (lexer->current[lexer->current_len - 1] == NEW_LINE) lexerNewLine(lexer);
    }
}

Token lexerCreateToken(Lexer *lexer, TokenType type) {
    Token token;
    token.type = type;
    token.raw = tokenSliceCreate(lexer->current, lexer->current_len);
    if ( tokenTypeIsLiteral(type) ) tokenSetValue(&token);
    // TODO
}