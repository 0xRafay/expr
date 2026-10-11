#include "parser.h"
#include "../lexer/lexer.h"

// something is wrong rn,
// How it was before:
// normal tree was right-associative, with no precendence
// What I have Done:
// Made tree actually top down. by replacing recursion, and using while loops
// add precendence

Token forward(TokenList *tokenlist, size_t *pos) {
    return tokenlist->token[(*pos)++];
}
/* returns token at current positon */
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
/* 
 * - forwards by one character 
 * - makes a number token, meaning it has no leaf nodes
 */
Node *parse_num(TokenList *tokenlist, size_t *pos) {
    Token t = forward(tokenlist, pos);
    if (t.type == NUM) {
        return mek_num(t.value);
    }
    fprintf(stderr, "error: expected a number (type = 0), got type %d\n",
            t.type);
    exit(1);
}

Node *parse_mult_and_div(TokenList *tokenlist, size_t *pos) {

    Node *left = parse_num(tokenlist, pos);
    // in an expr, an op on the right side is not garunteed. potential edge case
    Token op_token = peek(tokenlist, pos);

    // in the first iteration
    // by this point, i assume, we have <num> <op>

    while (op_token.type == MULT || op_token.type == DIV) {

        forward(tokenlist, pos);

        Node *right = parse_num(tokenlist, pos);
        left = mek_op(op_token.type, left, right);
        op_token = peek(tokenlist, pos);
    }
    return left;
}

// top-down, left-to-right, left-associative
Node *parse_plus_and_minus(TokenList *tokenlist, size_t *pos) {
    // for now, it can make something like
    // <NUM> <OP> <NUM> <OP> <NUM> ...
    // left op right left op right

    // when i write this, i assume it as mult and div
    // because, for the tree to have precendence,
    // we need to first eval mult and div
    Node *left = parse_mult_and_div(tokenlist, pos);

    // not actually the op_token, but we assume it is.
    Token op_token = peek(tokenlist, pos);

    while (op_token.type == PLUS || op_token.type == MINUS) {
        forward(tokenlist, pos);
        // recursion happens here
        Node *right = parse_mult_and_div(tokenlist, pos);
        left = mek_op(op_token.type, left, right);
        op_token = peek(tokenlist, pos);
    }
    return left;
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

Node *parser(TokenList *tokenlist) {
    size_t pos = 0;

    Node *root = parse_plus_and_minus(tokenlist, &pos);

    printf("\nAST!!!\n\n");
    print_ast(root, 0);

    return root;
}
