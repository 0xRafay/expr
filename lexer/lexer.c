#include "./lexer.h"
// the lexer is mostly complete.
// TODO: Make a way to store the lex output in some sort of a list
bool lexer(const char *input) {
    // size of the input, ik rn its just 200, but, ill see if i make it dynamic
    // anytime soon
    size_t sizeOfInput = strlen(input);
    // starting position from the user input
    size_t pos = 0;
    
    // ok
    while (pos < sizeOfInput) {
        char c = input[pos];

        // ill assume i dont need to worry about whitespaces etc.
        if (c == ' ' || c == '\t' || c == '\n') {
            pos++;
            continue;
        }

        Token t;
        
        // the same converting chars to decimal
        if (c >= '0' && c <= '9') {
            long value = 0;
            while (pos < sizeOfInput && input[pos] >= '0' &&
                   input[pos] <= '9') {
                value = value * 10 + (input[pos] - '0');
                pos++;
            }
            t.type = NUM;
            t.value = value;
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

        printf("token: type=%d value=%fd\n", t.type, t.value);
    }

    return true;
}
