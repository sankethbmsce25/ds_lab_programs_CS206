#include <stdio.h>

#define MAX 5

int queue[MAX];
int front = -1;
int rear = -1;

void insert(int item) {
    if (rear == MAX - 1) {
        printf("Queue Overflow! Cannot insert %d.\n", item);
        return;
    }
    if (front == -1) {
        front = 0;
    }
    queue[++rear] = item;
    printf("%d inserted into queue.\n", item);
}

void deleteItem(void) {
    if (front == -1 || front > rear) {
        printf("Queue Empty! Cannot delete.\n");
        return;
    }
    printf("Deleted element: %d\n", queue[front++]);
    if (front > rear) {
        front = rear = -1;
    }
}

void display(void) {
    if (front == -1 || front > rear) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue elements (front to rear): ");
    for (int i = front; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");
}

int main(void) {
    int choice, item;

    printf(" Linear Queue Simulation Using Array (SIZE : %d) \n", MAX);
    while (1) {
        printf("\n1. Insert\n2. Delete\n3. Display\n4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter integer to insert: ");
                if (scanf("%d", &item) == 1) {
                    insert(item);
                }
                break;
            case 2:
                deleteItem();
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
