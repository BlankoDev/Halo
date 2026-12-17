#ifndef LEXER_H
#define LEXER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

extern const char NEWLINE_CHAR = '\n';

enum TokenType {
  TOKEN_UNKNOWN,

  // keywords
  TOKEN_LET = 10,
  TOKEN_CONSTANT,
  TOKEN_FUNCTION,
  TOKEN_RETURN,
  TOKEN_GENERATOR,
  TOKEN_YIELD,
  TOKEN_STRUCTURE,
  TOKEN_STATIC,
  TOKEN_CLASS,
  TOKEN_PRIVATE,
  TOKEN_TEMPLATE,
  TOKEN_EXCLUDE,
  TOKEN_PLACEHOLDER,
  TOKEN_ENUMERATION,
  TOKEN_IF,
  TOKEN_ELSE,
  TOKEN_MATCH,
  TOKEN_CASE,
  TOKEN_DEFAULT,
  TOKEN_DO,
  TOKEN_WHILE,
  TOKEN_FOR,
  TOKEN_LOOP,
  TOKEN_BREAK,
  TOKEN_CONTINUE,
  TOKEN_REPEAT,
  TOKEN_IN,
  TOKEN_IS,
  TOKEN_EXISTS,
  TOKEN_COPY,
  TOKEN_EXIT,
  TOKEN_IMPORT,
  TOKEN_FROM,
  TOKEN_OR,
  TOKEN_AND,
  TOKEN_NOT,
  TOKEN_ZERO,

  // operators
  TOKEN_ADD = 50,
  TOKEN_SUB,
  TOKEN_DIV,
  TOKEN_MUL,
  TOKEN_MOD,
  TOKEN_BOR,
  TOKEN_BAND,
  TOKEN_ASSIGN,
  TOKEN_EQUAL,
  TOKEN_NEQUAL,
  TOKEN_LTHAN,
  TOKEN_GTHAN,
  TOKEN_LETHAN,
  TOKEN_GETHAN,

  // delimiters
  TOKEN_COMMA = 70,
  TOKEN_DOT,
  TOKEN_COLON,
  TOKEN_LBRACE,
  TOKEN_RBRACE,
  TOKEN_LBRACKET,
  TOKEN_RBRACKET,
  TOKEN_LPARENT,
  TOKEN_RPARENT,
  TOKEN_ARROW,

  // literals
  TOKEN_BOOL_LITERAL = 80,
  TOKEN_INT_LITERAL,
  TOKEN_FLOAT_LITERAL,
  TOKEN_CHAR_LITERAL,
  TOKEN_STRING_LITERAL,

  // specials
  TOKEN_IDENTIFIER = 90,
  TOKEN_NEWLINE,
  TOKEN_EOF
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
  int null_value;
  bool bool_value;
  int64_t int_value;
  double float_value;
  char char_value;
  struct TokenSlice string_value; // value is &raw[1], len is raw.len - 2, Note that this is a COPY
};

struct Token {
  enum TokenType type;
  struct TokenSlice raw;
  struct TokenPosition position;
  union TokenValue value;
};

struct TokenStream {
  struct Token *tokens;
  size_t size;
};

typedef enum TokenType TokenType;
typedef struct TokenSlice TokenSlice;
typedef struct TokenPosition TokenPosition;
typedef union TokenValue TokenValue;
typedef struct TokenStream TokenStream;
typedef struct Token Token;

bool token_type_is_unknown(TokenType type);
bool token_type_is_keyword(TokenType type);
bool token_type_is_operator(TokenType type);
bool token_type_is_delimiter(TokenType type);
bool token_type_is_literal(TokenType type);
bool token_type_is_special(TokenType type);

typedef struct Lexer Lexer;

Lexer lexer_create(char *buffer);

void lexer_step(Lexer *lexer);

void lexer_walk(Lexer *lexer, int size);

void lexer_run(Lexer *lexer);

#endif