#include "parser.h"
#include "../lexer/lexer.h"
#include <stdio.h>
#include <stdlib.h>

size_t pos = 0;

// a parser is supposed to take the TokenList
// and try to form an AST
// so, i now need nodes with data from tokenlist
// rn, how is it supposed to take tokenlist.
// well, tokenlist is a pointer to a dynamic array.
// so does that mean that tokenlist is just tokenlist[0],
// well, no actually cuz its a dynamic array.

// here tokenlist is passed by pointer.
// tokenlist contains type struct Token + some info about the tokens, like.
// tokencount token cap
Token forward(TokenList *tokenlist) { return tokenlist->token[pos++]; }

Node *node_init(TokenType type) {
    Node *n = malloc(sizeof *n);
    if (!n) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    n->kind = type;
    return n;
}
void parser(TokenList *tokenlist) {}
