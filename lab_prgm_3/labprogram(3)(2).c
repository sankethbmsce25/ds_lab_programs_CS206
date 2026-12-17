#include <stdio.h>

#define MAX 5

int cqueue[MAX];
int front = -1;
int rear = -1;

void insert(int item) {
    if ((rear + 1) % MAX == front) {
        printf("Circular Queue Overflow! Cannot insert %d.\n", item);
        return;
    }
    if (front == -1) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % MAX;
    }
    cqueue[rear] = item;
    printf("%d inserted into circular queue.\n", item);
}

void deleteItem(void) {
    if (front == -1) {
        printf("Circular Queue Empty! Cannot delete.\n");
        return;
    }
    printf("Deleted element: %d\n", cqueue[front]);
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

void display(void) {
    if (front == -1) {
        printf("Circular Queue is empty.\n");
        return;
    }
    printf("Circular Queue elements: ");
    int i = front;
    while (1) {
        printf("%d ", cqueue[i]);
        if (i == rear) {
            break;
        }
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main(void) {
    int choice, item;

    printf("Circular Queue Simulation Using Array (SIZE : %d) \n", MAX);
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
