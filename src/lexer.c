#include "lexer.h"
#include "lexicon.h"
#include "safemem.h"
#include "utils/errors.h"
#include "utils/type_conversion.c"
#include <stdio.h>
#include <string.h>

const char NEWLINE_CHAR = '\n';

const char ERROR_FORMAT_STRING[] = "error [%d]: lexer - Invalid character '%c' at line %lld column %lld";

const char WHITESPACES_CHARS[] = "\t\r ";
const char FLOAT_CHARS[] = ".0123456789";
const char *NUMBER_CHARS = &FLOAT_CHARS[1];
const char FLOAT_SEPARATOR = '.';
const char IDENTIFIER_CHARS[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

const char CHAR_DELIMITER = '\'';
const char STRING_DELIMITER = '"';

const char LITERAL_TRUE[] = "true";
const size_t LITERAL_TRUE_LEN = 4;

const char LITERAL_FALSE[] = "false";
const size_t LITERAL_FALSE_LEN = 5;

bool is_whitespace(char character) { return strchr(WHITESPACES_CHARS, character) == NULL; }

bool token_type_is_unknown(TokenType type) { return type == TOKEN_UNKNOWN; }
bool token_type_is_keyword(TokenType type) { return 10 <= type && type < 50; }
bool token_type_is_operator(TokenType type) { return 50 <= type && type < 70; }
bool token_type_is_delimiter(TokenType type) { return 70 <= type && type < 80; }
bool token_type_is_literal(TokenType type) { return 80 <= type && type < 90; }
bool token_type_is_special(TokenType type) { return 90 <= type && type < 100; }

bool token_slice_compare_str(const char *string, int len, TokenSlice slice) {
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
    TokenSlice tokenSlice = {value, len};
    return tokenSlice;
}

void token_stream_add(TokenStream *stream, Token *token) {
    if (stream->tokens == NULL) stream->tokens = safe_allocate( sizeof(Token) );
    else stream->tokens = safe_reallocate( stream->tokens, sizeof(Token) * (stream->size + 1) );
    stream->tokens[stream->size] = *token;
}

struct Lexer {
    char *buffer;
    const char *current;
    size_t current_len;
    int64_t line, column;
    TokenStream stream;
};

Lexer lexer_create(char *buffer) {
    Lexer lexer = {buffer, &buffer[0], 0, 1, 0};
    lexer.stream = (TokenStream) {NULL, 0};
    return lexer;
}

void lexer_new_line(Lexer *lexer) {
    ++lexer->line;
    lexer->column = 0;
}

void lexer_skip_whitespaces(Lexer *lexer) {
    while ( is_whitespace(*lexer->current) ) {
        ++lexer->current;
        ++lexer->column;
    }
}

void lexer_create_token(Lexer *lexer, TokenType type) {
    TokenSlice raw = token_slice_create(lexer->current, lexer->current_len);
    Token token = {type, raw, lexer->line, lexer->column};
    if (token_type_is_literal(type)) token_set_value(&token);
    lexer->current += lexer->current_len;
    lexer->current_len = 0;
    token_stream_add(&lexer->stream, &token);
}

bool lexer_check_spelling(Lexer *lexer, const LexiconEntry *entry) {
    for (size_t char_index = 0; char_index < entry->spelling_size; ++char_index) {
        char source_current = *(lexer->current + char_index);
        char entry_current = entry->spelling[char_index];
        if (source_current != entry_current) return false;
    }
    lexer->current_len = entry->spelling_size;
    return true;
}

bool lexer_check_lexicon_entry(Lexer *lexer, const LexiconEntry *entry) {
    bool result = lexer_check_spelling(lexer, entry);
    if (result) lexer_create_token(lexer, entry->token);
    return result;
}

bool lexer_check_lexicon(Lexer *lexer) {
    const LexiconBranch *branch = &LEXICON[*lexer->current];
    for (size_t entry_index = 0; entry_index < branch->entry_count; ++entry_index)
        if (lexer_check_lexicon_entry(lexer, branch->entries + entry_index)) return true;
    return false;
}

bool lexer_check_bool_true(Lexer *lexer) {
    if (strncmp(lexer->current, LITERAL_TRUE, LITERAL_TRUE_LEN) == 0) {
        lexer->current_len = LITERAL_TRUE_LEN;
        lexer_create_token(lexer, TOKEN_BOOL_LITERAL);
        return true;
    } return false;
}

bool lexer_check_bool_false(Lexer *lexer) {
    if (strncmp(lexer->current, LITERAL_FALSE, LITERAL_FALSE_LEN) == 0) {
        lexer->current_len = LITERAL_FALSE_LEN;
        lexer_create_token(lexer, TOKEN_BOOL_LITERAL);
        return true;
    } return false;
}

bool lexer_check_bool_literal(Lexer *lexer) {
    if (lexer_check_bool_true(lexer)) return true;
    else if (lexer_check_bool_false(lexer)) return true;
    return false;
}

bool lexer_check_number_literal(Lexer *lexer) { // TO CLEAN: this function is absolute trash
    if (strchr(FLOAT_CHARS, *lexer->current) != NULL) return false;
    size_t separator_count = 0;
    size_t char_index;
    for (char_index = 0; !is_whitespace( *(lexer->current + char_index) ); ++char_index) {
        if (*(lexer->current + char_index) == FLOAT_SEPARATOR) ++separator_count;
        if ( strchr( FLOAT_CHARS, *(lexer->current + char_index) ) != NULL ) return false;
    } 
    lexer->current_len = char_index + 1;
    if (separator_count == 1) lexer_create_token(lexer, TOKEN_FLOAT_LITERAL);
    else if (separator_count > 1) return false;
    else lexer_create_token(lexer, TOKEN_INT_LITERAL);
    return true;
}

bool lexer_check_char_literal(Lexer *lexer) { // TO IMPROVE: error if never closed will not be very precise
    if (*lexer->current != CHAR_DELIMITER) return false;
    if (*(lexer->current + 2) != CHAR_DELIMITER) return false;
    lexer->current_len = 3;
    lexer_create_token(lexer, TOKEN_CHAR_LITERAL);
    return true;
}

bool lexer_check_string_literal(Lexer *lexer) { // TO IMPROVE: error if never closed will not be very precise
    if (*lexer->current != STRING_DELIMITER) return false;
    size_t char_index;
    for (char_index = 0; *(lexer->current + char_index) != STRING_DELIMITER; ++char_index)
        if (*(lexer->current + char_index) == '\0' || *(lexer->current + char_index) == '\n') return false;
    lexer->current_len = char_index + 1;
    lexer_create_token(lexer, TOKEN_STRING_LITERAL);
    return true;
}

bool lexer_check_literals(Lexer *lexer) {
    if ( lexer_check_bool_literal(lexer)   ) return true;
    if ( lexer_check_number_literal(lexer) ) return true;
    if ( lexer_check_char_literal(lexer)   ) return true;
    if ( lexer_check_string_literal(lexer) ) return true;
    return false;
}

bool lexer_check_newline(Lexer *lexer) {
    if (*lexer->current != NEWLINE_CHAR) return false;
    while ((*lexer->current + 1) == NEWLINE_CHAR) ++lexer->current;
    lexer->current_len = 1;
    lexer_create_token(lexer, TOKEN_NEWLINE);
    return true;
}

bool lexer_check_indentifier(Lexer *lexer) {
    if ( strchr(NUMBER_CHARS, *lexer->current) == NULL ) return false;
    size_t char_index;
    for (char_index = 0; !is_whitespace( *(lexer->current + char_index) ); ++char_index)
        if ( strchr( IDENTIFIER_CHARS, *(lexer->current + char_index) ) != NULL ) return false;
    lexer->current_len = char_index + 1;
    lexer_create_token(lexer, TOKEN_STRING_LITERAL);
    return true;
}

bool lexer_check_specials(Lexer *lexer) {
    if ( lexer_check_newline(lexer)     ) return true;
    if ( lexer_check_indentifier(lexer) ) return true;
    return false;
}

void lexer_error(Lexer *lexer) {
    fprintf(stderr, ERROR_FORMAT_STRING, LEXER_ERROR_CODE, *lexer->current, lexer->line, lexer->column);
    safe_exit(LEXER_ERROR_CODE);
}

void lexer_run(Lexer *lexer) {
    while (*lexer->current != '\0') {
        lexer_skip_whitespaces(lexer);
        if ( lexer_check_lexicon(lexer)  ) continue;
        if ( lexer_check_literals(lexer) ) continue;
        if ( lexer_check_specials(lexer) ) continue;
        else lexer_error(lexer);
    }
}