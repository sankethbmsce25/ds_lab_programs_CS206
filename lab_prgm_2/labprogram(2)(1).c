#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top < MAX - 1) {
        stack[++top] = ch;
    }
}

char pop(void) {
    if (top == -1) {
        return '\0';
    }
    return stack[top--];
}

char peek(void) {
    if (top == -1) {
        return '\0';
    }
    return stack[top];
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

int isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

void infixToPostfix(const char *infix, char *postfix) {
    int j = 0;
    top = -1;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (isalnum((unsigned char)ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (top != -1 && peek() != '(') {
                postfix[j++] = pop();
            }
            if (peek() == '(') {
                pop();
            }
        } else if (isOperator(ch)) {
            while (top != -1 && peek() != '(' &&
                   precedence(peek()) >= precedence(ch)) {
                postfix[j++] = pop();
            }
            push(ch);
        }
    }

    while (top != -1) {
        char ch = pop();
        if (ch != '(') {
            postfix[j++] = ch;
        }
    }
    postfix[j] = '\0';
}

int main(void) {
    char infix[MAX], postfix[MAX];

    printf("Infix to Postfix Conversion Program\n");
    printf("Enter a valid parenthesized infix expression: ");
    if (fgets(infix, sizeof(infix), stdin) == NULL) {
        return 1;
    }
    infix[strcspn(infix, "\r\n")] = '\0';

    infixToPostfix(infix, postfix);

    printf("Infix Expression  : %s\n", infix);
    printf("Postfix Expression: %s\n", postfix);

    return 0;
}
