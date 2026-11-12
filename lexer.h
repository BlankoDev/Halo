#ifndef LEXER_H
#define LEXER_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

const char NEW_LINE_CHAR = '\n';

enum TokenType {
    UNKNOWN,

    // keywords
    LET = 10,
    CONSTANT,
    FUNCTION, RETURN,
    GENERATOR, YIELD,
    STRUCTURE, STATIC,
    CLASS, PRIVATE,
    TEMPLATE, EXCLUDE,
    PLACEHOLDER,
    ENUMERATION,
    IF, ELSE,
    MATCH, CASE, DEFAULT,
    DO, WHILE,
    FOR,
    LOOP, BREAK, CONTINUE,
    REPEAT,
    IN, IS,
    EXISTS, COPY,
    EXIT,
    IMPORT, FROM,
    
    // operators
    ADD = 50, SUB, DIV, MUL, MOD,
    BOR, BAND,
    ASSIGN,
    EQUAL, NEQUAL,
    GTHAN, LTHAN,
    GETHAN, LETHAN,

    // delimiters
    COMMA = 70, DOT,
    COLON,
    LBRACE, RBRACE,
    LBRACKET, RBRACKET,
    LPARENT, RPARENT,
    ARROW,

    // literals
    ZERO_LITERAL = 80,
    BOOL_LITERAL,
    INT_LITERAL,
    FLOAT_LITERAL,
    CHAR_LITERAL,
    STRING_LITERAL,
    
    // specials
    IDENTIFIER = 90,
    NEWLINE,
    TEOF
};

struct TokenSlice {
    const char *value;
    size_t len;
};

struct TokenPosition {
    int line;
    int column;
};

union TokenValue {
    bool   bool_value;
    int64_t   int_value;
    double float_value;
    char   char_value;
    struct TokenSlice string_value;  // points to raw[1], len is raw.len - 2
};

struct Token {
    enum TokenType type;
    struct TokenSlice raw;
    struct TokenPosition position;
    union TokenValue value;
};

typedef enum TokenType TokenType;
typedef struct TokenSlice TokenSlice;
typedef struct TokenPosition TokenPosition;
typedef union TokenValue TokenValue;
typedef struct Token Token;

bool tokenTypeIsUnknown(TokenType type);
bool tokenTypeIsKeyword(TokenType type);
bool tokenTypeIsOperator(TokenType type);
bool tokenTypeIsDelimiter(TokenType type);
bool tokenTypeIsLiteral(TokenType type);
bool tokenTypeIsSpecial(TokenType type);

typedef struct Lexer Lexer;

Lexer lexerCreate(char *buffer);

void lexerStep(Lexer *lexer, int size);

void lexerWalk(Lexer *lexer, int size);

#endif