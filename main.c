#include <stdio.h>
#include "lexer/lexer.h"
#include "lexer/lexer.c"

int main() {
    char input[200];

    printf("Enter Expr: ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error!\n");
    }
    printf("%s", input);

    lexer(input);
    return 0;
}
