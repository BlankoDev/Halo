/*
    Define the lexicon of the language.
    The lexer than use lexic to generate tokens.
    the only tokens not in the lexic are: literals and identifiers
*/

#ifndef LEXICON_H
#define LEXICON_H

#include "lexer.h"

/* One spelling of a token: e.g. { TOKEN_PLUS, "+" } */
struct LexiconEntry {
    TokenType token;
    const char *spelling;
} LexiconEntry;

/* All tokens that begin with a given character. */
struct LexiconBranch {
    char leading_char;
    const struct LexiconEntry *entries;
    size_t entry_count;
} LexiconBranch;

/* The lexicon: dispatch table indexed by leading character. */
extern const struct LexiconBranch LEXICON[];
extern const size_t LEXICON_BRANCH_COUNT;

typedef struct LexiconBranch LexiconBranch;
typedef struct LexiconEntry LexiconEntry;
#endif