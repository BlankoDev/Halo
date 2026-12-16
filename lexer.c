#include "lexer.h"
#include "utils/type_conversion.c"
#include "lexicon.h"
#include <string.h>

const char WHITESPACES_CHARS[] = "\t\r ";

bool is_whitespace(char character){ return index(WHITESPACES_CHARS, character) != NULL; }

bool token_type_is_unknown(TokenType type) { return type == TOKEN_UNKNOWN; }
bool token_type_is_keyword(TokenType type) { return 10 <= type < 50; }
bool token_type_is_operator(TokenType type) { return 50 <= type < 70; }
bool token_type_is_delimiter(TokenType type) { return 70 <= type < 80; }
bool token_type_is_literal(TokenType type) { return 80 <= type < 90; }
bool token_type_is_special(TokenType type) { return 90 <= type < 100; }

bool token_slice_compare_str(const char * string, int len, TokenSlice slice) {
    if (len != slice.len) return false;
    for (size_t idx = 0; idx < len; ++idx)
        if (string[idx] != slice.value[idx]) return false;
    return true;
}

void token_set_value(Token *token) {
    if (token->type == TOKEN_BOOL_LITERAL) token->value.bool_value = raw_to_bool(token->raw);
    else if (token->type == TOKEN_INT_LITERAL) token->value.int_value = token_slice_to_int(token->raw);
    else if (token->type == TOKEN_FLOAT_LITERAL) token->value.float_value = token_slice_to_float(token->raw);
    else if (token->type == TOKEN_CHAR_LITERAL) token->value.char_value = raw_to_char(token->raw);
    else if (token->type == TOKEN_STRING_LITERAL) token->value.string_value = raw_to_string(token->raw);
    else token->value.null_value = 0;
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


void lexer_step(Lexer *lexer){ 
    while ( is_whitespace(*lexer->current) ) {
        ++lexer->current;
        ++lexer->column;
    }
}

void lexer_walk(Lexer *lexer, int size){
    for (size_t idx = 0; idx < size; ++idx)
        lexer_step(lexer);
}

Token lexer_create_token(Lexer *lexer, TokenType type) {
    Token token;
    token.type = type;
    token.raw = token_slice_create(lexer->current, lexer->current_len);
    if ( token_type_is_literal(type) ) token_set_value(&token);
    token.position.line = lexer->line;
    token.position.column = lexer->column;
    return token;
}

bool lexer_check_lexicon(Lexer *lexer) {
    const LexiconBranch *branch = &LEXICON[*lexer->current];
    for (size_t idx = 0; idx < branch->entry_count; ++idx) {
        // TO DO
    }
}

bool lexer_check_literals(Lexer *lexer) {
    // TODO
}

bool lexer_check_specials(Lexer *lexer) {
    // TODO
}

void lexer_run(Lexer *lexer){
    while (*lexer->current != '\0') {
        if ( lexer_check_lexicon(lexer)  ) continue;
        if ( lexer_check_literals(lexer)   ) continue;
        if ( lexer_check_specials(lexer)   ) continue;
    }
}