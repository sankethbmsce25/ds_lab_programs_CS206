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

void deleteFirst(void) {
    if (head == NULL) {
        printf("List is empty! Cannot delete first element.\n");
        return;
    }
    Node *temp = head;
    head = head->next;
    printf("Deleted first element: %d\n", temp->data);
    free(temp);
}

void deleteLast(void) {
    if (head == NULL) {
        printf("List is empty! Cannot delete last element.\n");
        return;
    }
    if (head->next == NULL) {
        printf("Deleted last element: %d\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    Node *temp = head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    printf("Deleted last element: %d\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
}

void deleteSpecified(int key) {
    if (head == NULL) {
        printf("List is empty! Cannot delete %d.\n", key);
        return;
    }
    if (head->data == key) {
        Node *temp = head;
        head = head->next;
        printf("Deleted specified element: %d\n", temp->data);
        free(temp);
        return;
    }
    Node *curr = head;
    while (curr->next != NULL && curr->next->data != key) {
        curr = curr->next;
    }
    if (curr->next == NULL) {
        printf("Element %d not found in the list.\n", key);
        return;
    }
    Node *temp = curr->next;
    curr->next = temp->next;
    printf("Deleted specified element: %d\n", temp->data);
    free(temp);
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
    int choice, n, key;

    printf(" Singly Linked List: Deletion Operations : \n");
    while (1) {
        printf("\n1. Create Linked List\n2. Delete First Element\n");
        printf("3. Delete Specified Element\n4. Delete Last Element\n");
        printf("5. Display List\n6. Exit\n");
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
                deleteFirst();
                break;
            case 3:
                printf("Enter element to delete: ");
                if (scanf("%d", &key) == 1) {
                    deleteSpecified(key);
                }
                break;
            case 4:
                deleteLast();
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
