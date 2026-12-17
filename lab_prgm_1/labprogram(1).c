#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int stack[MAX];
int top = -1;

void push(int item) {
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot push %d (stack is full).\n", item);
        return;
    }
    stack[++top] = item;
    printf("%d pushed onto stack.\n", item);
}

void pop(void) {
    if (top == -1) {
        printf("Stack Underflow! Cannot pop (stack is empty).\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

void display(void) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements (top to bottom):\n");
    for (int i = top; i >= 0; i--) {
        printf("  %d\n", stack[i]);
    }
}

int main(void) {
    int choice, item;

    printf("Stack Simulation Using Array (SIZE : %d )", MAX);
    while (1) {
        printf("\n1. Push\n2. Pop\n3. Display\n4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter element to push: ");
                if (scanf("%d", &item) == 1) {
                    push(item);
                }
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
