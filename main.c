#include "lexer/lexer.c"
#include "lexer/lexer.h"
#include "parser/parser.c"
#include "parser/parser.h"

int main() {
    // input is malformed rn
    char input[] = "90 + 60 * * 80 - 45 / 32 + 90";
    /*
        printf("Enter Expr: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            fprintf(stderr, "Error!\n");
        }
    */

    printf("%s\n", input);
    TokenList list = lexer(input);

    parser(&list);
    tokenlist_free(&list);

    return 0;
}
