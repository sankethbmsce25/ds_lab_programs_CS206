#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    int data;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

BSTNode *createNode(int data) {
    BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

BSTNode *insertBST(BSTNode *root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    if (data < root->data) {
        root->left = insertBST(root->left, data);
    } else if (data > root->data) {
        root->right = insertBST(root->right, data);
    } else {
        printf("Duplicate value %d ignored.\n", data);
    }
    return root;
}

void inorder(const BSTNode *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(const BSTNode *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(const BSTNode *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void displayTree(const BSTNode *root, int space) {
    if (root == NULL) return;
    space += 5;
    displayTree(root->right, space);
    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->data);
    displayTree(root->left, space);
}

void freeBST(BSTNode *root) {
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

int main(void) {
    BSTNode *root = NULL;
    int choice, n, val;

    printf(" Binary Search Tree (BST): Construction & Traversals :\n");
    while (1) {
        printf("\n1. Insert Element(s)\n2. In-order Traversal\n3. Pre-order Traversal\n");
        printf("4. Post-order Traversal\n5. Display Tree Structure\n6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("How many elements to insert? ");
                if (scanf("%d", &n) == 1 && n > 0) {
                    printf("Enter %d integer(s): ", n);
                    for (int i = 0; i < n; i++) {
                        if (scanf("%d", &val) == 1) {
                            root = insertBST(root, val);
                        }
                    }
                }
                break;
            case 2:
                printf("In-order Traversal  : ");
                inorder(root);
                printf("\n");
                break;
            case 3:
                printf("Pre-order Traversal : ");
                preorder(root);
                printf("\n");
                break;
            case 4:
                printf("Post-order Traversal: ");
                postorder(root);
                printf("\n");
                break;
            case 5:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("BST Structure (rotated 90 deg counter-clockwise):\n");
                    displayTree(root, 0);
                }
                break;
            case 6:
                freeBST(root);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    freeBST(root);
    return 0;
}
