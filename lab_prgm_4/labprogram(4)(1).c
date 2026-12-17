#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *head = NULL;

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

void insertEnd(int data) {
    Node *newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
        return;
    }
    Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void createList(int n) {
    int val;
    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        if (scanf("%d", &val) == 1) {
            insertEnd(val);
        }
    }
    printf("Linked list created with %d node(s).\n", n);
}

void insertFirst(int data) {
    Node *newNode = createNode(data);
    newNode->next = head;
    head = newNode;
    printf("%d inserted at the beginning.\n", data);
}

void insertAtPosition(int data, int pos) {
    if (pos < 1) {
        printf("Invalid position! Position must be >= 1.\n");
        return;
    }
    if (pos == 1) {
        insertFirst(data);
        return;
    }
    Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Position %d is out of bounds.\n", pos);
        return;
    }
    Node *newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
    printf("%d inserted at position %d.\n", data, pos);
}

void displayList(void) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return;
    }
    printf("Linked List: ");
    Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(void) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    int choice, n, val, pos;

    printf("Singly Linked List: Create & Insert :\n");
    while (1) {
        printf("\n1. Create Linked List\n2. Insert at Beginning\n3. Insert at Any Position\n");
        printf("4. Insert at End\n5. Display List\n6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                freeList();
                printf("Enter number of nodes: ");
                if (scanf("%d", &n) == 1 && n >= 0) {
                    createList(n);
                }
                break;
            case 2:
                printf("Enter value to insert at beginning: ");
                if (scanf("%d", &val) == 1) {
                    insertFirst(val);
                }
                break;
            case 3:
                printf("Enter value and position: ");
                if (scanf("%d %d", &val, &pos) == 2) {
                    insertAtPosition(val, pos);
                }
                break;
            case 4:
                printf("Enter value to insert at end: ");
                if (scanf("%d", &val) == 1) {
                    insertEnd(val);
                    printf("%d inserted at the end.\n", val);
                }
                break;
            case 5:
                displayList();
                break;
            case 6:
                freeList();
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    freeList();
    return 0;
}
