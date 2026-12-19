#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <klee/klee.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct BST {
    struct TreeNode* root;
};

struct TreeNode* createNode(int _val) {
    struct TreeNode* newNode = (struct TreeNode*) malloc(sizeof(struct TreeNode));
    newNode->val = _val;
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
            } else {
                node = node->left;
            }
        } else {
            if (node->right == NULL) {
                node->right = createNode(val);
                return;
            } else {
                node = node->right;
            }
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

int main() {
    int values[4];
    klee_make_symbolic(values, sizeof(values), "values");

    for (int i = 0; i < 4; i++) {
        klee_assume(values[i] >= 1);
        klee_assume(values[i] <= 8);
    }
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
            klee_assume(values[i] != values[j]);
        }
    }
    klee_assume(values[0] != 1);
    klee_assume(values[2] != 3);

    struct BST tree;
    tree.root = NULL;

    for (int i = 0; i < 4; i++) {
        insert(&tree, values[i]);
    }

    for (int i = 1; i <= 4; i += 2) {
        int deleteVal = i;
        deleteNode(tree.root, deleteVal);
    }

    assert(!search(&tree, values[0]));
    assert(!search(&tree, values[2]));
    return 0;
}
