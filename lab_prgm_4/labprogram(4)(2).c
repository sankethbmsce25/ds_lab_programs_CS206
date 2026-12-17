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

void insertSorted(int data) {
    Node *newNode = createNode(data);
    if (head == NULL || head->data >= data) {
        newNode->next = head;
        head = newNode;
        printf("%d inserted in sorted order.\n", data);
        return;
    }
    Node *curr = head;
    while (curr->next != NULL && curr->next->data < data) {
        curr = curr->next;
    }
    newNode->next = curr->next;
    curr->next = newNode;
    printf("%d inserted in sorted order.\n", data);
}

void searchElement(int key) {
    Node *temp = head;
    int pos = 1;
    while (temp != NULL) {
        if (temp->data == key) {
            printf("Element %d found at position %d.\n", key, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Element %d not found in the list.\n", key);
}

int countNodes(void) {
    int count = 0;
    Node *temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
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
    int choice, val;

    printf(" Singly Linked List: Sorted Insert, Search & Count :\n");
    while (1) {
        printf("\n1. Insert (Sorted)\n2. Search Element\n3. Count Nodes\n4. Display List\n5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                if (scanf("%d", &val) == 1) {
                    insertSorted(val);
                }
                break;
            case 2:
                printf("Enter element to search: ");
                if (scanf("%d", &val) == 1) {
                    searchElement(val);
                }
                break;
            case 3:
                printf("Total number of nodes: %d\n", countNodes());
                break;
            case 4:
                displayList();
                break;
            case 5:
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
