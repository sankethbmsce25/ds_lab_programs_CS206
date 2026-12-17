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
    } else {
        DNode *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
        node->prev = temp;
    }
    printf("%d inserted at end.\n", data);
}

void insertRightOfKey(int newVal, int key) {
    DNode *curr = head;
    while (curr != NULL && curr->data != key) {
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Key %d not found in the list.\n", key);
        return;
    }
    DNode *node = createNode(newVal);
    node->next = curr->next;
    node->prev = curr;
    if (curr->next != NULL) {
        curr->next->prev = node;
    }
    curr->next = node;
    printf("Inserted %d to the right of %d.\n", newVal, key);
}

void searchDLL(int key) {
    DNode *curr = head;
    int pos = 1;
    while (curr != NULL) {
        if (curr->data == key) {
            printf("Element %d found at position %d.\n", key, pos);
            return;
        }
        curr = curr->next;
        pos++;
    }
    printf("Element %d not found.\n", key);
}

void displayForward(void) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    printf("Forward : ");
    for (DNode *t = head; t != NULL; t = t->next) {
        printf("%d ", t->data);
    }
    printf("\n");
}

void displayBackward(void) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    DNode *t = head;
    while (t->next != NULL) {
        t = t->next;
    }
    printf("Backward: ");
    while (t != NULL) {
        printf("%d ", t->data);
        t = t->prev;
    }
    printf("\n");
}

void freeDLL(void) {
    while (head != NULL) {
        DNode *temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    int choice, val, key;

    printf(" Doubly Linked List: Search, Insert Right & Bidirectional Display :\n");
    while (1) {
        printf("\n1. Insert at End\n2. Insert Right of Key\n3. Search Element\n");
        printf("4. Display Forward & Backward\n5. Exit\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &val) == 1) insertEnd(val);
                break;
            case 2:
                printf("Enter new value and target key: ");
                if (scanf("%d %d", &val, &key) == 2) insertRightOfKey(val, key);
                break;
            case 3:
                printf("Enter key to search: ");
                if (scanf("%d", &key) == 1) searchDLL(key);
                break;
            case 4:
                displayForward();
                displayBackward();
                break;
            case 5:
                freeDLL();
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    freeDLL();
    return 0;
}
