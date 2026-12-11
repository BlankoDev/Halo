#include "lexicon.h"
#include "lexer.h"

#define ARRAY_LEN(array) (sizeof(array) / sizeof((array)[0]))
#define ENTRY(token, string)  { (token), (string) }

#define BRANCH(c, ...)  { (c), (const LexiconEntry[]){ __VA_ARGS__ }, ARRAY_LEN(((const LexiconEntry[]){ __VA_ARGS__ })) }

const LexiconBranch LEXICON[] = {
    BRANCH( 'a', ENTRY(TOKEN_AND, "and") ),
    BRANCH( 'b', ENTRY(TOKEN_BREAK, "break") ),
    BRANCH( 'c', ENTRY(TOKEN_CASE, "case"), ENTRY(TOKEN_COPY, "copy"), ENTRY(TOKEN_CLASS, "class"), ENTRY(TOKEN_CONSTANT, "constant"), ENTRY(TOKEN_CONTINUE, "continue") ),
    BRANCH( 'd', ENTRY(TOKEN_DO, "do"), ENTRY(TOKEN_DEFAULT, "default") ),
    BRANCH( 'e', ENTRY(TOKEN_ELSE, "else"), ENTRY(TOKEN_EXIT, "exit"), ENTRY(TOKEN_EXISTS, "exists"), ENTRY(TOKEN_EXCLUDE, "exclude"), ENTRY(TOKEN_ENUMERATION, "enumeration") ),
    BRANCH( 'f', ENTRY(TOKEN_FOR, "for"), ENTRY(TOKEN_FROM, "from"), ENTRY(TOKEN_FUNCTION, "function") ),
    BRANCH( 'g', ENTRY(TOKEN_GENERATOR, "generator") ),
    BRANCH( 'i', ENTRY(TOKEN_IF, "if"), ENTRY(TOKEN_IN, "in"), ENTRY(TOKEN_IS, "is"), ENTRY(TOKEN_IMPORT, "import") ),
    BRANCH( 'l', ENTRY(TOKEN_LET, "let"), ENTRY(TOKEN_LOOP, "loop") ),
    BRANCH( 'm', ENTRY(TOKEN_MATCH, "match") ),
    BRANCH( 'n', ENTRY(TOKEN_NOT, "not") ),
    BRANCH( 'o', ENTRY(TOKEN_OR, "or") ),
    BRANCH( 'p', ENTRY(TOKEN_PRIVATE, "private"), ENTRY(TOKEN_PLACEHOLDER, "placeholder") ),
    BRANCH( 'r', ENTRY(TOKEN_REPEAT, "repeat"), ENTRY(TOKEN_RETURN, "return") ),
    BRANCH( 's', ENTRY(TOKEN_STATIC, "static"), ENTRY(TOKEN_STRUCTURE, "structure") ),
    BRANCH( 't', ENTRY(TOKEN_TEMPLATE, "template") ),
    BRANCH( 'w', ENTRY(TOKEN_WHILE, "while") ),
    BRANCH( 'y', ENTRY(TOKEN_YIELD, "yield") ),
    BRANCH( '!', ENTRY(TOKEN_NEQUAL, "!=") ),
    BRANCH( '%', ENTRY(TOKEN_MOD, "%") ),
    BRANCH( '&', ENTRY(TOKEN_BAND, "&") ),
    BRANCH( '(', ENTRY(TOKEN_LPARENT , "(") ),
    BRANCH( ')', ENTRY(TOKEN_RPARENT , ")") ),
    BRANCH( '*', ENTRY(TOKEN_MUL, "*") ),
    BRANCH( '+', ENTRY(TOKEN_ADD, "+") ),
    BRANCH( ',', ENTRY(TOKEN_COMMA , ",") ),
    BRANCH( '-', ENTRY(TOKEN_SUB, "-"), ENTRY(TOKEN_ARROW, "->") ),
    BRANCH( '.', ENTRY(TOKEN_DOT , ".") ),
    BRANCH( '/', ENTRY(TOKEN_DIV, "/") ),
    BRANCH( ':', ENTRY(TOKEN_COLON , ":") ),
    BRANCH( '<', ENTRY(TOKEN_LTHAN, "<"), ENTRY(TOKEN_LETHAN, "<=") ),
    BRANCH( '=', ENTRY(TOKEN_ASSIGN, "="), ENTRY(TOKEN_EQUAL, "==") ),
    BRANCH( '>', ENTRY(TOKEN_GTHAN, ">"), ENTRY(TOKEN_GETHAN, ">=") ),
    BRANCH( '[', ENTRY(TOKEN_LBRACKET , "[") ),
    BRANCH( ']', ENTRY(TOKEN_RBRACKET , "]") ),
    BRANCH( '{', ENTRY(TOKEN_LBRACE , "{") ),
    BRANCH( '|', ENTRY(TOKEN_BOR, "|") ),
    BRANCH( '}', ENTRY(TOKEN_RBRACE , "}") )
};

const size_t LEXICON_BRANCH_COUNT = ARRAY_LEN(LEXICON);