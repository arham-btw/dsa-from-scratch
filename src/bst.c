#include <dsa/bst.h>
#include <dsa/queue.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static BSTNode *bst_node_create(int data) {
    BSTNode *node = calloc(1, sizeof(BSTNode));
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

static BSTNode *insert(int val, BSTNode *root) {
    if (root == NULL) {
        BSTNode *node = bst_node_create(val);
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

void bst_inorder(BSTNode *root) {
    if (root == NULL)
        return;

    bst_inorder(root->left);
    printf("%d ", root->data);
    bst_inorder(root->right);
}

static void bst_nodes_destroy(BSTNode *root) {
    if (!root)
        return;

    bst_nodes_destroy(root->left);
    bst_nodes_destroy(root->right);
    free(root);
}

static BSTNode *delete(int val, BSTNode *root, bool *deleted) {
    if (root == NULL)
        return NULL;

    if (root->data == val) {
        if (root->left != NULL && root->right != NULL) {
            BSTNode *curr = root->right;
            while (curr->left != NULL) {
                curr = curr->left;
            }
            root->data = curr->data;
            root->right = delete(curr->data, root->right, deleted);
            return root;
        }

        if (root->left != NULL) {
            BSTNode *temp = root->left;
            free(root);
            *deleted = true;
            return temp;
        }

        if (root->right != NULL) {
            BSTNode *temp = root->right;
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

bool bst_search(int val, BSTNode *root) {
    if (root == NULL)
        return false;

    if (val < root->data) {
        return bst_search(val, root->left);
    }

    if (val > root->data) {
        return bst_search(val, root->right);
    }

    return true;
}

BSTNode *bst_min(BSTNode *root) {
    if (root == NULL)
        return NULL;
    BSTNode *curr = root;
    while (curr->left != NULL) {
        curr = curr->left;
    }

    return curr;
}

BSTNode *bst_max(BSTNode *root) {
    if (root == NULL)
        return NULL;
    BSTNode *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }

    return curr;
}

int bst_height(BSTNode *root) {
    if (root == NULL) {
        return -1; // Use -1 if counting edges (leaf = 0), or 0 if counting nodes (leaf = 1)
    }

    int left_h = bst_height(root->left);
    int right_h = bst_height(root->right);

    return 1 + (left_h > right_h ? left_h : right_h);
}

void bst_bfs(BST *tree) {
    if (!tree || !tree->root)
        return;

    Queue *q = queue_create(tree->size);
    if (!q)
        return;

    enqueue(q, tree->root);
    while (q->size > 0) {
        BSTNode *curr = (BSTNode *)dequeue(q);
        printf("%d ", curr->data);
        if (curr->left != NULL)
            enqueue(q, curr->left);
        if (curr->right != NULL)
            enqueue(q, curr->right);
    }
    free(q);

    printf("\n");
}


void bst_destroy(BST *tree) {
    if (!tree)
        return;

    bst_nodes_destroy(tree->root);
    free(tree);
}
