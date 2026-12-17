#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

int stack[MAX];
int top = -1;

void push(int val) {
    if (top == MAX - 1) {
        printf("Stack Overflow!\n");
        exit(1);
    }
    stack[++top] = val;
}

int pop(void) {
    if (top == -1) {
        printf("Stack Underflow! Invalid postfix expression.\n");
        exit(1);
    }
    return stack[top--];
}

int evaluatePostfix(const char *expr) {
    top = -1;
    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (isdigit((unsigned char)ch)) {
            push(ch - '0');
        } else {
            int op2 = pop();
            int op1 = pop();
            switch (ch) {
                case '+': push(op1 + op2); break;
                case '-': push(op1 - op2); break;
                case '*': push(op1 * op2); break;
                case '/':
                    if (op2 == 0) {
                        printf("Error: Division by zero!\n");
                        exit(1);
                    }
                    push(op1 / op2);
                    break;
                default:
                    printf("Invalid operator '%c'!\n", ch);
                    exit(1);
            }
        }
    }
    return pop();
}

int main(void) {
    char expr[MAX];

    printf(" Postfix Expression Evaluation Using Stack :\n");
    printf("Enter a valid postfix expression (single-digit operands): ");
    if (fgets(expr, sizeof(expr), stdin) == NULL) {
        return 1;
    }
    expr[strcspn(expr, "\r\n")] = '\0';

    int result = evaluatePostfix(expr);
    printf("Postfix Expression: %s\n", expr);
    printf("Evaluated Result  : %d\n", result);

    return 0;
}
