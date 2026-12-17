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
    if (root == NULL) return createNode(data);
    if (data < root->data) root->left = insertBST(root->left, data);
    else if (data > root->data) root->right = insertBST(root->right, data);
    return root;
}

BSTNode *searchBST(BSTNode *root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return searchBST(root->left, key);
    return searchBST(root->right, key);
}

BSTNode *findMin(BSTNode *root) {
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

BSTNode *deleteBST(BSTNode *root, int key, int *deleted) {
    if (root == NULL) return NULL;
    if (key < root->data) {
        root->left = deleteBST(root->left, key, deleted);
    } else if (key > root->data) {
        root->right = deleteBST(root->right, key, deleted);
    } else {
        *deleted = 1;
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }
        BSTNode *succ = findMin(root->right);
        root->data = succ->data;
        root->right = deleteBST(root->right, succ->data, deleted);
    }
    return root;
}

int height(const BSTNode *root) {
    if (root == NULL) return 0;
    int lh = height(root->left);
    int rh = height(root->right);
    return (lh > rh ? lh : rh) + 1;
}

int countNodes(const BSTNode *root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int countLeaves(const BSTNode *root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

void inorder(const BSTNode *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void freeBST(BSTNode *root) {
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}

int main(void) {
    BSTNode *root = NULL;
    int choice, n, val, key;

    printf(" Binary Search Tree: Search, Delete & Properties :\n");
    while (1) {
        printf("\n1. Insert Elements\n2. Search Key\n3. Delete Key\n");
        printf("4. Tree Statistics & In-order\n5. Exit\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("How many elements? ");
                if (scanf("%d", &n) == 1 && n > 0) {
                    printf("Enter %d integer(s): ", n);
                    for (int i = 0; i < n; i++) {
                        if (scanf("%d", &val) == 1) root = insertBST(root, val);
                    }
                }
                break;
            case 2:
                printf("Enter key to search: ");
                if (scanf("%d", &key) == 1) {
                    printf("Key %d %s in BST.\n", key,
                           searchBST(root, key) ? "FOUND" : "NOT FOUND");
                }
                break;
            case 3:
                printf("Enter key to delete: ");
                if (scanf("%d", &key) == 1) {
                    int deleted = 0;
                    root = deleteBST(root, key, &deleted);
                    printf(deleted ? "Deleted %d from BST.\n" : "Key %d not found.\n", key);
                }
                break;
            case 4:
                printf("In-order Elements: ");
                inorder(root);
                printf("\nTotal Nodes: %d | Leaf Nodes: %d | Height: %d\n",
                       countNodes(root), countLeaves(root), height(root));
                break;
            case 5:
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
