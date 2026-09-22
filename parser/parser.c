#include "parser.h"
#include "../lexer/lexer.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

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
Token forward(TokenList *tokenlist, size_t *pos) {
    return tokenlist->token[(*pos)++];
}
Token peek(TokenList *tokenlist, size_t *pos) { return tokenlist->token[*pos]; }

Node *node_init() {

    Node *n = malloc(sizeof *n);

    if (!n) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    n->kind = 0; // default is literal
    n->value = 0;
    n->as.pair.left = NULL;
    n->as.pair.right = NULL;

    return n;
}
// so my goal is to build an AST, how do i build it?
// an AST is supposed to have nodes, so first i need to build a node.
// my initial plan was to have one func to make a new node. and give it info
// based on what i have in the token
// but, that would or possibly could make a mess, so i plan on seperating the
// functions to make the tokens
// the first thing i need to do is to make a number node. and see how that would
// look like. a num node does not have a left or right, it just has a value, an
// op node will have a pointer to left and right. and those pointer will be
// pointing to either another op or num in a default case
// so, lets not worry about that right now.

Node *mek_num(double value) {
    Node *n = node_init();

    n->kind = NUM;
    n->value = value;

    return n;
}
Node *mek_op(TokenType op, Node *left, Node *right) {
    Node *n = node_init();

    n->kind = op;
    n->as.pair.left = left;
    n->as.pair.right = right;

    return n;
}
void print_ast(Node *node, int indent) {
    if (node == NULL) {
        return;
    }
    for (int i = 0; i < indent; i++) {
        printf("    ");
    }
    if (node->kind == NUM) {
        printf("NUM(%.2f)\n", node->value);
    } else {
        printf("OP(%d)\n", node->kind);

        print_ast(node->as.pair.left, indent + 1);
        print_ast(node->as.pair.right, indent + 1);
    }
}

Node *parse_num(TokenList *tokenlist, size_t *pos) {
    Token t = forward(tokenlist, pos);
    return mek_num(t.value);
}
// some recursion is supposed to happening here.
// soo??
// its gonna use parse_num
Node *parse_expr(TokenList *tokenlist, size_t *pos) {
    Node *left = parse_num(tokenlist, pos);

    // not actually the op_token, but we assume it is.
    Token op_token = peek(tokenlist, pos);

    if (op_token.type == PLUS || op_token.type == MINUS ||
        op_token.type == DIV || op_token.type == MULT) {

        forward(tokenlist, pos);

        Node *right = parse_expr(tokenlist, pos);

        return mek_op(op_token.type, left, right);
    }
    return left;
}
void parser(TokenList *tokenlist) {
    size_t pos = 0;
    // left of an op (+, -, /, *)
    //
    // NOTE: need to make this recursively search and get all expressions
    // rn, it only grabs 3 tokens
    // *gasp* TIME FOR A RECURSIVE DESCENT PARSER
    
    Node *root = parse_expr(tokenlist, &pos);

    printf("\nAST!!!\n\n");
    print_ast(root, 0);
}
