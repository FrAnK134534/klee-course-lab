#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct BST {
    struct TreeNode* root;
};

struct TreeNode* createNode(int val) {
    struct TreeNode* newNode = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    if (newNode == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    newNode->val = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void insert(struct BST* tree, int val) {
    if (tree->root == NULL) {
        tree->root = createNode(val);
        return;
    }

    struct TreeNode* node = tree->root;
    while (node != NULL) {
        if (val < node->val) {
            if (node->left == NULL) {
                node->left = createNode(val);
                return;
            }
            node = node->left;
        } else if (val > node->val) {
            if (node->right == NULL) {
                node->right = createNode(val);
                return;
            }
            node = node->right;
        } else {
            return;
        }
    }
}

int search(struct BST* tree, int val) {
    struct TreeNode* node = tree->root;
    while (node != NULL) {
        if (val == node->val) {
            return 1;
        } else if (val < node->val) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return 0;
}

void inorderTraversal(struct TreeNode* node) {
    if (node == NULL) {
        return;
    }
    inorderTraversal(node->left);
    printf("%d ", node->val);
    inorderTraversal(node->right);
}

void printInorder(struct BST* tree) {
    inorderTraversal(tree->root);
}

struct TreeNode* minValueNode(struct TreeNode* node) {
    struct TreeNode* current = node;
    while (current != NULL && current->left != NULL) {
        current = current->left;
    }
    return current;
}

struct TreeNode* deleteNode(struct TreeNode* root, int key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->val) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->val) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            struct TreeNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct TreeNode* temp = root->left;
            free(root);
            return temp;
        } else {
            struct TreeNode* temp = minValueNode(root->right);
            root->val = temp->val;
            root->right = deleteNode(root->right, temp->val);
        }
    }
    return root;
}

void freeTree(struct TreeNode* node) {
    if (node == NULL) {
        return;
    }
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main(int argc, char **argv) {
    struct BST *tree = (struct BST*)malloc(sizeof(struct BST));
    if (tree == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }
    tree->root = NULL;

    for (int i = 1; i < argc; i++) {
        int insertVal = atoi(argv[i]);
        insert(tree, insertVal);
    }

    printInorder(tree);
    printf("\n");

    for (int i = 1; i < argc; i += 2) {
        int deleteVal = atoi(argv[i]);
        tree->root = deleteNode(tree->root, deleteVal);
    }

    printInorder(tree);
    printf("\n");

    freeTree(tree->root);
    free(tree);
    return 0;
}
