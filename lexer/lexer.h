#ifndef LEXER
#define LEXER

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    NUM,
    PLUS,
    MINUS,
    DIV,
    MULT,
    EOF_TOK,
} TokenType;

// each of these tokens would have a token type,
// what value it has, what its length is is.
// so, this is like one node inside a tree.
typedef struct {
    TokenType type;
    double value;
} Token;

// supposed to store a list of Tokens, and their count too
typedef struct TokenList {
    Token *token;
    size_t count;
    size_t cap;
} TokenList;

TokenList lexer(const char *input);

#endif // !LEXER
