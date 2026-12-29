#include "queue.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    struct Node *left;
    struct Node *right;
    int data;
} Node;

typedef struct {
    Node *root;
    int size;

} BST;

Node *node_create(int data) {
    Node *node = calloc(1, sizeof(Node));
    if (!node)
        return NULL;

    node->left = NULL;
    node->right = NULL;
    node->data = data;

    return node;
}

BST *bst_create(void) {
    BST *bst = calloc(1, sizeof(BST));
    if (!bst)
        return NULL;

    bst->root = NULL;
    bst->size = 0;

    return bst;
}

static Node *insert(int val, Node *root) {
    if (root == NULL) {
        Node *node = node_create(val);
        if (!node)
            return NULL;
        root = node;
    }

    if (val < root->data) {
        root->left = insert(val, root->left);
    }

    if (val > root->data) {
        root->right = insert(val, root->right);
    }

    return root;
}

void bst_insert(int val, BST *tree) {
    tree->root = insert(val, tree->root);
    tree->size++;
}

void inorder_traverse(Node *root) {
    if (root == NULL)
        return;

    inorder_traverse(root->left);
    printf("%d ", root->data);
    inorder_traverse(root->right);
}

void nodes_destroy(Node *root) {
    if (!root)
        return;

    nodes_destroy(root->left);
    nodes_destroy(root->right);
    free(root);
}

static Node *delete(int val, Node *root, bool *deleted) {
    if (root == NULL)
        return NULL;

    if (root->data == val) {
        if (root->left != NULL && root->right != NULL) {
            Node *curr = root->right;
            while (curr->left != NULL) {
                curr = curr->left;
            }
            root->data = curr->data;
            root->right = delete(curr->data, root->right, deleted);
            return root;
        }

        if (root->left != NULL) {
            Node *temp = root->left;
            free(root);
            *deleted = true;
            return temp;
        }

        if (root->right != NULL) {
            Node *temp = root->right;
            free(root);
            *deleted = true;
            return temp;
        }

        free(root);
        *deleted = true;
        return NULL;
    }

    if (val < root->data) {
        root->left = delete(val, root->left, deleted);
    }

    if (val > root->data) {
        root->right = delete(val, root->right, deleted);
    }

    return root;
}

void bst_delete(int val, BST *tree) {
    bool deleted = false;
    tree->root = delete(val, tree->root, &deleted);
    if (deleted)
        tree->size--;
}

bool bst_search(int val, Node *root) {
    if (root == NULL)
        return false;

    if (val < root->data) {
        bst_search(val, root->left);
    }

    if (val > root->data) {
        bst_search(val, root->right);
    }

    return true;
}

Node *bst_min(Node *root) {
    if (root == NULL)
        return NULL;
    Node *curr = root;
    while (curr->left != NULL) {
        curr = curr->left;
    }

    return curr;
}

Node *bst_max(Node *root) {
    if (root == NULL)
        return NULL;
    Node *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }

    return curr;
}

int bst_height(Node *root) {
    if (root == NULL) {
        return -1; // Use -1 if counting edges (leaf = 0), or 0 if counting nodes (leaf = 1)
    }

    int left_h = bst_height(root->left);
    int right_h = bst_height(root->right);

    return 1 + (left_h > right_h ? left_h : right_h);
}

void bfs(BST *tree) {
    if (!tree || !tree->root)
        return;

    Queue *q = queue_create(tree->size);
    if (!q)
        return;

    enqueue(q, tree->root);
    while (q->size > 0) {
        Node *curr = (Node *)dequeue(q);
        printf("%d ", curr->data);
        if (curr->left != NULL)
            enqueue(q, curr->left);
        if (curr->right != NULL)
            enqueue(q, curr->right);
    }
    free(q);

    printf("\n");
}

int main(void) {
    BST *tree = bst_create();
    bst_insert(50, tree);
    bst_insert(42, tree);
    bst_insert(58, tree);
    bst_insert(39, tree);
    bst_insert(63, tree);
    bst_insert(71, tree);
    bst_insert(29, tree);
    bst_insert(17, tree);
    bst_insert(79, tree);

    inorder_traverse(tree->root);
    printf("\n");

    // bst_delete(50, tree);
    // inorder_traverse(tree->root);
    // printf("\n");

    printf("%d\n", tree->root->data);
    bfs(tree);

    nodes_destroy(tree->root);
    free(tree);

    return 0;
}
