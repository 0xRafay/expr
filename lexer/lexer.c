#include "./lexer.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
// the lexer is mostly complete.
// TODO: Make a way to store the lex output in some sort of a list

// just testing things out
void tokenlist_init(struct TokenList *list) {
    list->token = NULL;
    list->count = 0;
    list->cap = 0;
}

// supposed to allocate the TokenList, so we can store the tokens
bool tokenlist_push(struct TokenList *list, Token t) {

    if (list->count >= list->cap) {

        size_t new_cap;

        if (list->cap == 0) {
            new_cap = 8;
        } else {
            new_cap = list->cap * 2;
        }
        Token *new_token = realloc(list->token, new_cap * sizeof(Token));

        if (!new_token) {
            return false;
        }
        // token, was basically the pointer to the struct `Token`
        // so, this just makes or "reallocs" the size of the struct,
        // and assigns the "new" address to this pointer
        list->token = new_token;
        list->cap = new_cap;
    }

    list->token[list->count++] = t;
    return true;
}

void tokenlist_print(struct TokenList *list) {
    printf("TokenList count = %zu cap = %zu\n", list->count, list->cap);

    for (size_t i = 0; i < list->count; i++) {
        printf("type = [%d]\n", list->token[i].type);
        printf("value = [%fd]\n", list->token[i].value);
    }
}

bool lexer(const char *input) {

    size_t sizeOfInput = strlen(input);
    size_t pos = 0;

    struct TokenList token_list;
    tokenlist_init(&token_list);

    // ok
    while (pos < sizeOfInput) {
        char c = input[pos];
        Token t;

        if (c == ' ' || c == '\t' || c == '\n') {
            pos++;
            continue;
        }

        if (c >= '0' && c <= '9') {
            long value = 0;
            while (pos < sizeOfInput && input[pos] >= '0' &&
                   input[pos] <= '9') {
                value = value * 10 + (input[pos] - '0');
                pos++;
            }
            t.type = NUM;
            t.value = (double)value;
        } else {
            switch (c) {
            case '+':
                t.type = PLUS;
                t.value = 0;
                pos++;
                break;
            case '-':
                t.type = MINUS;
                t.value = 0;
                pos++;
                break;
            case '*':
                t.type = MULT;
                t.value = 0;
                pos++;
                break;
            case '/':
                t.type = DIV;
                t.value = 0;
                pos++;
                break;
            default:
                fprintf(stderr, "unknown char: '%c'\n", c);
                return false;
            }
        }
        tokenlist_push(&token_list, t);
    }

    tokenlist_print(&token_list);
    return true;
}
