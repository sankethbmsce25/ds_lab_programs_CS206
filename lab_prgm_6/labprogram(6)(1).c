#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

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

Node *insertEnd(Node *head, int data) {
    Node *newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node *createList(const char *label) {
    Node *head = NULL;
    int n, val;
    printf("Enter number of elements for %s: ", label);
    if (scanf("%d", &n) != 1) {
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        printf("  Element %d: ", i + 1);
        if (scanf("%d", &val) == 1) {
            head = insertEnd(head, val);
        }
    }
    return head;
}

void displayList(const Node *head, const char *label) {
    printf("%s: ", label);
    if (head == NULL) {
        printf("Empty\n");
        return;
    }
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void sortList(Node *head) {
    if (head == NULL) {
        return;
    }
    for (Node *i = head; i->next != NULL; i = i->next) {
        for (Node *j = i->next; j != NULL; j = j->next) {
            if (i->data > j->data) {
                int tmp = i->data;
                i->data = j->data;
                j->data = tmp;
            }
        }
    }
}

Node *reverseList(Node *head) {
    Node *prev = NULL, *curr = head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

Node *concatenateLists(Node *head1, Node *head2) {
    if (head1 == NULL) {
        return head2;
    }
    Node *temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;
    return head1;
}

void freeList(Node *head) {
    while (head != NULL) {
        Node *temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    Node *list1 = NULL;
    Node *list2 = NULL;
    int choice;

    printf(" Singly Linked List: Sort, Reverse & Concatenate :\n");
    list1 = createList("List 1");
    list2 = createList("List 2");

    while (1) {
        printf("\n1. Display Lists\n2. Sort List 1\n3. Reverse List 1\n");
        printf("4. Concatenate List 2 onto List 1\n5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                displayList(list1, "List 1");
                displayList(list2, "List 2");
                break;
            case 2:
                sortList(list1);
                printf("List 1 sorted.\n");
                displayList(list1, "List 1");
                break;
            case 3:
                list1 = reverseList(list1);
                printf("List 1 reversed.\n");
                displayList(list1, "List 1");
                break;
            case 4:
                list1 = concatenateLists(list1, list2);
                list2 = NULL;
                printf("List 2 concatenated to List 1.\n");
                displayList(list1, "Concatenated List 1");
                break;
            case 5:
                freeList(list1);
                freeList(list2);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    freeList(list1);
    freeList(list2);
    return 0;
}
