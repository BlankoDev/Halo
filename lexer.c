#include "lexer.h"
#include <string.h>

const char ZERO_CHAR = '0';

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

int64_t tokenSliceToInt(TokenSlice slice) {
    int64_t output = 0;
    for (size_t index = 0; index < slice.len; ++index)
        output = output * 10 + (slice.value[index] - ZERO_CHAR);
    return output;
}

double floatParseInt(TokenSlice *slice, size_t *index) {
    double output = 0.0;
    for (; slice->value[*index] != '.'; ++*index)
        output = output * 10.0 + (slice->value[*index] - ZERO_CHAR);
    return output;
}

double floatParceFrac(TokenSlice *slice, size_t *index, double parsed) {
    double scale = 0.1;
    double output = parsed;
    for (; index < slice->len; ++*index) {
        output += (slice->value[*index] - ZERO_CHAR) * scale;
        scale *= 0.1;
    }
    return output;
}

double tokenSliceToFloat(TokenSlice slice) {
    size_t index = 0;
    double output = floatParseInt(&slice, &index);
    output = floatParceFrac(&slice, &index, output);
    return output;
}

bool rawToBool(TokenSlice raw) { return raw.value[0] == 't'; }

char rawToChar(TokenSlice raw) { return raw.value[1]; }

void tokenSetValue(Token *token) {
    if (token->type == BOOL_LITERAL) token->value.bool_value = rawToBool(token->raw);
    else if (token->type == INT_LITERAL) token->value.int_value = tokenSliceToInt(token->raw);
    else if (token->type == FLOAT_LITERAL) token->value.float_value = tokenSliceToFloat(token->raw);
    else if (token->type == CHAR_LITERAL) token->value.char_value = rawToChar(token->raw);
    else if (token->type == STRING_LITERAL) token->value.string_value = tokenSliceCreate(&token->raw.value[1], token->raw.len - 2);
    else token->value.int_value = 0;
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

/*
    FIXME : 
     - The function should skip whitespaces, 
       but the "source is the pool" system will not survive that...
       Whitespaces ends up in `Token.raw` because they can be between `Lexer.current` and `Lexer.current + Lexer.current_len`...
       To keep the lexer memory efficent, upgrade to a real hash based intern pool or equivalent.

     - The function has the wrong role : this one should only walk by one step, `lexerWalk` will be the one to atchive multiple steps.

     - The function should not skip newlines since they are tokens now.

     - The function should update `lexer->column`

    ### Don't forget to update the header once the fix is done
*/
void lexerStep(Lexer *lexer, int size){ 
    for (int count = 0; count < size; ++count) {
        ++lexer->current_len;
        if (lexer->current[lexer->current_len - 1] == NEW_LINE_CHAR) lexerNewLine(lexer);
    }
}

void lexerWalk(Lexer *lexer, int size); //TODO

Token lexerCreateToken(Lexer *lexer, TokenType type) {
    Token token;
    token.type = type;
    token.raw = tokenSliceCreate(lexer->current, lexer->current_len);
    if ( tokenTypeIsLiteral(type) ) tokenSetValue(&token);
    token.position.line = lexer->line;
    token.position.column = lexer->column;
    return token;
}