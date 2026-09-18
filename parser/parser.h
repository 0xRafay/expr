#ifndef PARSER_H
#define PARSER_H
#include "../lexer/lexer.h"

typedef struct Node {
    TokenType kind;
    double value;
    union {
        char op;
        struct {
            Node *left;
            Node *right;
        } pair;
    } as;
} Node;

void parser(TokenList *tokenlist);

#endif // !PARSER_H
