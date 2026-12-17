#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *top = NULL;
Node *front = NULL;
Node *rear = NULL;

Node *createNode(int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void push(int data) {
    Node *newNode = createNode(data);
    newNode->next = top;
    top = newNode;
    printf("[Stack] Pushed %d.\n", data);
}

void pop(void) {
    if (top == NULL) {
        printf("[Stack] Stack Underflow! Stack is empty.\n");
        return;
    }
    Node *temp = top;
    top = top->next;
    printf("[Stack] Popped: %d\n", temp->data);
    free(temp);
}

void displayStack(void) {
    if (top == NULL) {
        printf("[Stack] Stack is empty.\n");
        return;
    }
    printf("[Stack] Top -> ");
    for (Node *t = top; t != NULL; t = t->next) {
        printf("%d -> ", t->data);
    }
    printf("NULL\n");
}

void enqueue(int data) {
    Node *newNode = createNode(data);
    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    printf("[Queue] Enqueued %d.\n", data);
}

void dequeue(void) {
    if (front == NULL) {
        printf("[Queue] Queue Empty! Cannot dequeue.\n");
        return;
    }
    Node *temp = front;
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    printf("[Queue] Dequeued: %d\n", temp->data);
    free(temp);
}

void displayQueue(void) {
    if (front == NULL) {
        printf("[Queue] Queue is empty.\n");
        return;
    }
    printf("[Queue] Front -> ");
    for (Node *t = front; t != NULL; t = t->next) {
        printf("%d -> ", t->data);
    }
    printf("NULL\n");
}

void cleanup(void) {
    while (top != NULL) {
        Node *t = top;
        top = top->next;
        free(t);
    }
    while (front != NULL) {
        Node *t = front;
        front = front->next;
        free(t);
    }
    rear = NULL;
}

int main(void) {
    int choice, val;

    printf(" Stack & Queue Simulation Using Singly Linked List :  \n");
    while (1) {
        printf("\n1. Stack Push   2. Stack Pop    3. Display Stack\n");
        printf("4. Queue Insert 5. Queue Delete 6. Display Queue\n");
        printf("7. Exit\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                if (scanf("%d", &val) == 1) push(val);
                break;
            case 2:
                pop();
                break;
            case 3:
                displayStack();
                break;
            case 4:
                printf("Enter value to enqueue: ");
                if (scanf("%d", &val) == 1) enqueue(val);
                break;
            case 5:
                dequeue();
                break;
            case 6:
                displayQueue();
                break;
            case 7:
                cleanup();
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    cleanup();
    return 0;
}
