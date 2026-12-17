#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
    int data;
    struct DNode *prev;
    struct DNode *next;
} DNode;

DNode *head = NULL;

DNode *createNode(int data) {
    DNode *node = (DNode *)malloc(sizeof(DNode));
    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    node->data = data;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void insertEnd(int data) {
    DNode *node = createNode(data);
    if (head == NULL) {
        head = node;
        return;
    }
    DNode *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = node;
    node->prev = temp;
}

void createDLL(int n) {
    int val;
    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        if (scanf("%d", &val) == 1) {
            insertEnd(val);
        }
    }
    printf("Doubly linked list created with %d node(s).\n", n);
}

void insertLeftOfKey(int newVal, int key) {
    if (head == NULL) {
        printf("List is empty! Key %d not found.\n", key);
        return;
    }
    DNode *curr = head;
    while (curr != NULL && curr->data != key) {
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Target node with value %d not found.\n", key);
        return;
    }
    DNode *node = createNode(newVal);
    node->next = curr;
    node->prev = curr->prev;
    if (curr->prev != NULL) {
        curr->prev->next = node;
    } else {
        head = node;
    }
    curr->prev = node;
    printf("Inserted %d to the left of %d.\n", newVal, key);
}

void deleteByValue(int key) {
    if (head == NULL) {
        printf("List is empty! Cannot delete %d.\n", key);
        return;
    }
    DNode *curr = head;
    while (curr != NULL && curr->data != key) {
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Value %d not found in the list.\n", key);
        return;
    }
    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        head = curr->next;
    }
    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    }
    printf("Deleted node with value %d.\n", curr->data);
    free(curr);
}

void displayDLL(void) {
    if (head == NULL) {
        printf("Doubly linked list is empty.\n");
        return;
    }
    printf("Doubly Linked List: NULL <-> ");
    DNode *temp = head;
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeDLL(void) {
    while (head != NULL) {
        DNode *temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    int choice, n, val, key;

    printf(" Doubly Linked List: Primitive Operations :\n");
    while (1) {
        printf("\n1. Create Doubly Linked List\n2. Insert Left of a Node\n");
        printf("3. Delete Node by Value\n4. Display List\n5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                freeDLL();
                printf("Enter number of nodes: ");
                if (scanf("%d", &n) == 1 && n >= 0) {
                    createDLL(n);
                }
                break;
            case 2:
                printf("Enter new value and target node value: ");
                if (scanf("%d %d", &val, &key) == 2) {
                    insertLeftOfKey(val, key);
                }
                break;
            case 3:
                printf("Enter value to delete: ");
                if (scanf("%d", &key) == 1) {
                    deleteByValue(key);
                }
                break;
            case 4:
                displayDLL();
                break;
            case 5:
                freeDLL();
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    freeDLL();
    return 0;
}
