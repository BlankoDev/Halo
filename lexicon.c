#include "lexicon.h"
#include "lexer.h"
#include <string.h>

#define ARRAY_LEN(array) (sizeof(array) / sizeof((array)[0]))
#define ENTRY(token, string)  { (token), (string), (strlen(string)) }

#define BRANCH(...)  { (const LexiconEntry[]) { __VA_ARGS__ }, ARRAY_LEN(((const LexiconEntry[]) { __VA_ARGS__ })) }

const LexiconBranch LEXICON[LEXICON_BRANCH_SIZE] = {
/* a */    [97] = BRANCH( ENTRY(TOKEN_AND, "and") ),
/* b */    [98] = BRANCH( ENTRY(TOKEN_BREAK, "break") ),
/* c */    [99] = BRANCH( ENTRY(TOKEN_CASE, "case"), ENTRY(TOKEN_COPY, "copy"), ENTRY(TOKEN_CLASS, "class"), ENTRY(TOKEN_CONSTANT, "constant"), ENTRY(TOKEN_CONTINUE, "continue") ),
/* d */    [100] = BRANCH( ENTRY(TOKEN_DO, "do"), ENTRY(TOKEN_DEFAULT, "default") ),
/* e */    [101] = BRANCH( ENTRY(TOKEN_ELSE, "else"), ENTRY(TOKEN_EXIT, "exit"), ENTRY(TOKEN_EXISTS, "exists"), ENTRY(TOKEN_EXCLUDE, "exclude"), ENTRY(TOKEN_ENUMERATION, "enumeration") ),
/* f */    [102] = BRANCH( ENTRY(TOKEN_FOR, "for"), ENTRY(TOKEN_FROM, "from"), ENTRY(TOKEN_FUNCTION, "function") ),
/* g */    [103] = BRANCH( ENTRY(TOKEN_GENERATOR, "generator") ),
/* i */    [105] = BRANCH( ENTRY(TOKEN_IF, "if"), ENTRY(TOKEN_IN, "in"), ENTRY(TOKEN_IS, "is"), ENTRY(TOKEN_IMPORT, "import") ),
/* l */    [108] = BRANCH( ENTRY(TOKEN_LET, "let"), ENTRY(TOKEN_LOOP, "loop") ),
/* m */    [109] = BRANCH( ENTRY(TOKEN_MATCH, "match") ),
/* n */    [110] = BRANCH( ENTRY(TOKEN_NOT, "not") ),
/* o */    [111] = BRANCH( ENTRY(TOKEN_OR, "or") ),
/* p */    [112] = BRANCH( ENTRY(TOKEN_PRIVATE, "private"), ENTRY(TOKEN_PLACEHOLDER, "placeholder") ),
/* r */    [114] = BRANCH( ENTRY(TOKEN_REPEAT, "repeat"), ENTRY(TOKEN_RETURN, "return") ),
/* s */    [115] = BRANCH( ENTRY(TOKEN_STATIC, "static"), ENTRY(TOKEN_STRUCTURE, "structure") ),
/* t */    [116] = BRANCH( ENTRY(TOKEN_TEMPLATE, "template") ),
/* w */    [119] = BRANCH( ENTRY(TOKEN_WHILE, "while") ),
/* y */    [121] = BRANCH( ENTRY(TOKEN_YIELD, "yield") ),
/* z */    [122] = BRANCH( ENTRY(TOKEN_ZERO, "zero") ),
/* ! */    [33] = BRANCH( ENTRY(TOKEN_NEQUAL, "!=") ),
/* % */    [37] = BRANCH( ENTRY(TOKEN_MOD, "%") ),
/* & */    [38] = BRANCH( ENTRY(TOKEN_BAND, "&") ),
/* ( */    [40] = BRANCH( ENTRY(TOKEN_LPARENT, "(") ),
/* ) */    [41] = BRANCH( ENTRY(TOKEN_RPARENT, ")") ),
/* * */    [42] = BRANCH( ENTRY(TOKEN_MUL, "*") ),
/* + */    [43] = BRANCH( ENTRY(TOKEN_ADD, "+") ),
/* , */    [44] = BRANCH( ENTRY(TOKEN_COMMA, ",") ),
/* - */    [45] = BRANCH( ENTRY(TOKEN_SUB, "-"), ENTRY(TOKEN_ARROW, "->") ),
/* . */    [46] = BRANCH( ENTRY(TOKEN_DOT, ".") ),
/* / */    [47] = BRANCH( ENTRY(TOKEN_DIV, "/") ),
/* : */    [58] = BRANCH( ENTRY(TOKEN_COLON, ":") ),
/* < */    [60] = BRANCH( ENTRY(TOKEN_LTHAN, "<"), ENTRY(TOKEN_LETHAN, "<=") ),
/* = */    [61] = BRANCH( ENTRY(TOKEN_ASSIGN, "="), ENTRY(TOKEN_EQUAL, "==") ),
/* > */    [62] = BRANCH( ENTRY(TOKEN_GTHAN, ">"), ENTRY(TOKEN_GETHAN, ">=") ),
/* [ */    [91] = BRANCH( ENTRY(TOKEN_LBRACKET, "[") ),
/* ] */    [93] = BRANCH( ENTRY(TOKEN_RBRACKET, "]") ),
/* { */    [123] = BRANCH( ENTRY(TOKEN_LBRACE, "{") ),
/* | */    [124] = BRANCH( ENTRY(TOKEN_BOR, "|") ),
/* } */    [125] = BRANCH( ENTRY(TOKEN_RBRACE, "}") )
};