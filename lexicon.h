/*
    Define the lexicon of the language.
    The lexer than use lexicon to generate tokens.
    the only tokens not in the lexicon are: literals and identifiers
*/

#ifndef LEXICON_H
#define LEXICON_H
#define LEXICON_BRANCH_SIZE 256


#include "lexer.h"

/* One spelling of a token: e.g. { TOKEN_PLUS, "+" } */
struct LexiconEntry {
    TokenType token;
    const char *spelling;
} LexiconEntry;

struct LexiconBranch {
    const struct LexiconEntry *entries;
    size_t entry_count;
} LexiconBranch;

/* The lexicon: dispatch table indexed by leading character. */
extern const struct LexiconBranch LEXICON[];

typedef struct LexiconBranch LexiconBranch;
typedef struct LexiconEntry LexiconEntry;
#endif