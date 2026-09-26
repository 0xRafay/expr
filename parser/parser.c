#include "parser.h"
#include "../lexer/lexer.h"

// NOTE: Now, i need to find a way to add precendence to the tree.
// so it knows when or whats

// one way to add precendence is to parse * & / differently
// from + and - . cuz they behave differently.
// the current way the tree is always right associated.
// which isnt how math is supposed to work
//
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
    // n->kind = 0; // default is literal
    // n->as.value = 0;
    // n->as.pair.left = NULL;
    // n->as.pair.right = NULL;
    memset(n, 0, sizeof *n);
    return n;
}
Node *mek_num(double value) {
    Node *n = node_init();

    n->kind = NUM;
    n->as.value = value;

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
        printf("NUM(%.2f)\n", node->as.value);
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
Node *parse_terms(TokenList *tokenlist, size_t *pos) {

    Node *left = parse_num(tokenlist, pos);

    Token op_token = peek(tokenlist, pos);

    while (op_token.type == MULT || op_token.type == DIV) {
        forward(tokenlist, pos);
        Node *right = parse_num(tokenlist, pos);
        left = mek_op(op_token.type, left, right);
        op_token = peek(tokenlist, pos);
    }
    return left;
}

// top-down, left-to-right, left-associative
Node *parse_expr(TokenList *tokenlist, size_t *pos) {
    // for now, it can make something like
    // <NUM> <OP> <NUM> <OP> <NUM> ...
    Node *left = parse_terms(tokenlist, pos);

    // not actually the op_token, but we assume it is.
    Token op_token = peek(tokenlist, pos);

    while (op_token.type == PLUS || op_token.type == MINUS) {
        forward(tokenlist, pos);
        // recursion happens here
        Node *right = parse_terms(tokenlist, pos);
        left = mek_op(op_token.type, left, right);
        op_token = peek(tokenlist, pos);
    }
    return left;
}
void parser(TokenList *tokenlist) {
    size_t pos = 0;

    Node *root = parse_expr(tokenlist, &pos);

    printf("\nAST!!!\n\n");
    print_ast(root, 0);
}
