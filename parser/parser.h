#ifndef PARSER_H
#define PARSER_H
#include "../lexer/lexer.h"

typedef struct Node {
    TokenType kind;
    union {
        double value;
        struct {
            struct Node *left;
            struct Node *right;
        } pair;
    } as;
} Node;

void parser(TokenList *tokenlist);

#endif // !PARSER_H
