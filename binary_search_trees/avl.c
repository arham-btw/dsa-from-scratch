#include "queue.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    struct Node *left;
    struct Node *right;
    int height;
    int data;
} Node;

typedef struct {
    Node *root;
    int size;

} AVL;

Node *node_create(int data) {
    Node *node = calloc(1, sizeof(Node));
    if (!node)
        return NULL;

    node->left = NULL;
    node->right = NULL;
    node->data = data;
    node->height = 1;

    return node;
}

AVL *avl_create(void) {
    AVL *avl = calloc(1, sizeof(AVL));
    if (!avl)
        return NULL;

    avl->root = NULL;
    avl->size = 0;

    return avl;
}

static int max_int(int a, int b) { return a > b ? a : b; }

static int get_height(Node *n) { return n ? n->height : 0; }

static void update_height(Node *n) {
    if (!n)
        return;
    n->height = 1 + max_int(get_height(n->left), get_height(n->right));
}

static int get_balance(Node *n) { return n ? get_height(n->left) - get_height(n->right) : 0; }

static Node *rotate_right(Node *y) {
    if (!y || !y->left)
        return y;
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    update_height(y);
    update_height(x);

    return x;
}

static Node *rotate_left(Node *x) {
    if (!x || !x->right)
        return x;

    Node *y = x->right;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    update_height(x);
    update_height(y);

    return y;
}

static Node *rebalance(Node *node) {
    if (!node)
        return NULL;

    int bf = get_balance(node);
    if (bf > 1) {
        if (get_balance(node->left) < 0) {
            node->left = rotate_left(node->left); // LR case
        }
        return rotate_right(node);
    }

    if (bf < -1) {
        if (get_balance(node->right) > 0) {
            node->right = rotate_right(node->right); // RL case
        }

        return rotate_left(node);
    }

    return node;
}

static Node *insert(int val, Node *root, bool *inserted) {
    if (root == NULL) {
        Node *node = node_create(val);
        if (!node)
            return NULL;
        *inserted = true;
        return node; // you can return immediately here
    }

    if (val < root->data) {
        root->left = insert(val, root->left, inserted);
    } else if (val > root->data) {
        root->right = insert(val, root->right, inserted);
    } else {
        return root; // duplicate: skip height/rebalance work completely
    }

    update_height(root);
    return rebalance(root);
}

void avl_insert(int val, AVL *tree) {
    bool inserted = false;
    tree->root = insert(val, tree->root, &inserted);
    if (inserted) {
        tree->size++;
    }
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
            update_height(root);
            return rebalance(root);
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

    update_height(root);
    return rebalance(root);
}

void avl_delete(int val, AVL *tree) {
    bool deleted = false;
    tree->root = delete(val, tree->root, &deleted);
    if (deleted)
        tree->size--;
}

bool avl_search(int val, Node *root) {
    if (root == NULL)
        return false;

    if (val < root->data) {
        return avl_search(val, root->left);
    }

    if (val > root->data) {
        return avl_search(val, root->right);
    }

    return true;
}

Node *avl_min(Node *root) {
    if (root == NULL)
        return NULL;
    Node *curr = root;
    while (curr->left != NULL) {
        curr = curr->left;
    }

    return curr;
}

Node *avl_max(Node *root) {
    if (root == NULL)
        return NULL;
    Node *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }

    return curr;
}

int avl_height(Node *root) {
    if (root == NULL) {
        return -1; // Use -1 if counting edges (leaf = 0), or 0 if counting nodes (leaf = 1)
    }

    int left_h = avl_height(root->left);
    int right_h = avl_height(root->right);

    return 1 + (left_h > right_h ? left_h : right_h);
}

void bfs(AVL *tree) {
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
    AVL *tree = avl_create();
    avl_insert(30, tree);
    avl_insert(20, tree);
    avl_insert(10, tree);
    avl_insert(25, tree);
    avl_insert(27, tree);
    avl_insert(28, tree);
    avl_insert(5, tree);
    avl_insert(4, tree);

    // inorder_traverse(tree->root);
    // printf("\n");

    // avl_delete(50, tree);
    // inorder_traverse(tree->root);
    // printf("\n");

    // printf("%d\n", tree->root->data);
    bfs(tree);

    nodes_destroy(tree->root);
    free(tree);

    return 0;
}
