#include "lexer.h"
#include "utils/type_conversion.c"
#include <string.h>

bool token_type_is_unknown(TokenType type) { return type == UNKNOWN; }
bool token_type_is_keyword(TokenType type) { return 10 <= type < 50; }
bool token_type_is_operator(TokenType type) { return 50 <= type < 70; }
bool token_type_is_delimiter(TokenType type) { return 70 <= type < 80; }
bool token_type_is_literal(TokenType type) { return 80 <= type < 90; }
bool token_type_is_special(TokenType type) { return 90 <= type < 100; }

bool token_slice_compare_str(const char * string, int len, TokenSlice slice) {
    if (len != slice.len) return false;
    for (size_t index; index < len; ++index)
        if (string[index] != slice.value[index]) return false;
    return true;
}

void token_set_value(Token *token) {
    if (token->type == BOOL_LITERAL) token->value.bool_value = raw_to_bool(token->raw);
    else if (token->type == INT_LITERAL) token->value.int_value = token_slice_to_int(token->raw);
    else if (token->type == FLOAT_LITERAL) token->value.float_value = token_slice_to_float(token->raw);
    else if (token->type == CHAR_LITERAL) token->value.char_value = raw_to_char(token->raw);
    else if (token->type == STRING_LITERAL) token->value.string_value = token_slice_create(&token->raw.value[1], token->raw.len - 2);
    else token->value.int_value = 0;
}

TokenSlice token_slice_create(const char *value, size_t len) {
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

Lexer lexer_create(char *buffer) {
    Lexer lexer;
    lexer.buffer = buffer;
    lexer.current = &buffer[0];
    lexer.current_len = 0;
    lexer.line = 1;
    lexer.column = 0;
    return lexer;
}

void lexer_new_line(Lexer *lexer) {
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
void lexer_step(Lexer *lexer, int size){ 
    for (int count = 0; count < size; ++count) {
        ++lexer->current_len;
        if (lexer->current[lexer->current_len - 1] == NEW_LINE_CHAR) lexerNewLine(lexer);
    }
}

void lexer_walk(Lexer *lexer, int size); //TODO

Token lexer_create_token(Lexer *lexer, TokenType type) {
    Token token;
    token.type = type;
    token.raw = token_slice_create(lexer->current, lexer->current_len);
    if ( token_type_is_literal(type) ) token_set_value(&token);
    token.position.line = lexer->line;
    token.position.column = lexer->column;
    return token;
}