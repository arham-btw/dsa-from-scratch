#include "queue.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*CompareFn)(const void *a, const void *b);
typedef void (*VisitFn)(void *);

typedef struct Node {
    struct Node *left;
    struct Node *right;
    int height;
    void *data;
} Node;

typedef struct {
    Node *root;
    int size;
    CompareFn cmp;

} AVL;

Node *node_create(void *data) {
    Node *node = calloc(1, sizeof(Node));
    if (!node)
        return NULL;

    node->left = NULL;
    node->right = NULL;
    node->data = data;
    node->height = 1;

    return node;
}

AVL *avl_create(CompareFn cmp) {
    AVL *avl = calloc(1, sizeof(AVL));
    if (!avl)
        return NULL;

    avl->root = NULL;
    avl->size = 0;
    avl->cmp = cmp;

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

static Node *insert(void *val, Node *root, CompareFn cmp, bool *inserted) {
    if (root == NULL) {
        Node *node = node_create(val);
        if (!node)
            return NULL;
        *inserted = true;
        return node; // you can return immediately here
    }

    int c = cmp(val, root->data);
    if (c < 0) {
        root->left = insert(val, root->left, cmp, inserted);
    } else if (c > 0) {
        root->right = insert(val, root->right, cmp, inserted);
    } else {
        return root; // duplicate: skip height/rebalance work completely
    }

    update_height(root);
    return rebalance(root);
}

void avl_insert(void *val, AVL *tree) {
    bool inserted = false;
    tree->root = insert(val, tree->root, tree->cmp, &inserted);
    if (inserted) {
        tree->size++;
    }
}

void inorder_traverse(Node *root, VisitFn visit) {
    if (!root || !visit)
        return;

    inorder_traverse(root->left, visit);
    visit(root->data);
    inorder_traverse(root->right, visit);
}

void nodes_destroy(Node *root) {
    if (!root)
        return;

    nodes_destroy(root->left);
    nodes_destroy(root->right);
    free(root);
}

static Node *delete(void *val, Node *root, CompareFn cmp, bool *deleted) {
    if (root == NULL)
        return NULL;

    int c = cmp(val, root->data);
    if (c == 0) {
        if (root->left != NULL && root->right != NULL) {
            Node *curr = root->right;
            while (curr->left != NULL) {
                curr = curr->left;
            }
            root->data = curr->data;
            root->right = delete(curr->data, root->right, cmp, deleted);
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

    if (c < 0) {
        root->left = delete(val, root->left, cmp, deleted);
    }

    if (c > 0) {
        root->right = delete(val, root->right, cmp, deleted);
    }

    update_height(root);
    return rebalance(root);
}

void avl_delete(void *val, AVL *tree) {
    bool deleted = false;
    tree->root = delete(val, tree->root, tree->cmp, &deleted);
    if (deleted)
        tree->size--;
}

bool avl_search(void *val, Node *root, CompareFn cmp) {
    if (root == NULL)
        return false;

    int c = cmp(val, root->data);
    if (c < 0) {
        return avl_search(val, root->left, cmp);
    }

    if (c > 0) {
        return avl_search(val, root->right, cmp);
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

void bfs(AVL *tree, VisitFn visit) {
    if (!tree || !tree->root)
        return;

    Queue *q = queue_create(tree->size);
    if (!q)
        return;

    enqueue(q, tree->root);
    while (q->size > 0) {
        Node *curr = (Node *)dequeue(q);
        visit(curr->data);
        if (curr->left != NULL)
            enqueue(q, curr->left);
        if (curr->right != NULL)
            enqueue(q, curr->right);
    }
    free(q);

    printf("\n");
}

static int string_cmp(const void *str_a, const void *str_b) {
    const unsigned char *a = (const unsigned char *)str_a;
    const unsigned char *b = (const unsigned char *)str_b;

    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) {
        i++;
    }

    return a[i] - b[i];
}

static int double_cmp(const void *a, const void *b) {
    if (*(double *)a > *(double *)b) {
        return 1;
    } else if (*(double *)a < *(double *)b) {
        return -1;
    } else {
        return 0;
    }
}

static void print_string(void *data) { printf("%s ", (char *)data); }

static void print_double(void *data) { printf("%f ", *(double *)data); }

int main(void) {
    AVL *tree = avl_create(string_cmp);
    avl_insert("arham", tree);
    avl_insert("ahmed", tree);
    avl_insert("anas", tree);
    avl_insert("ahsan", tree);
    avl_insert("ali", tree);
    avl_insert("aaftab", tree);
    avl_insert("asghar", tree);

    AVL *double_tree = avl_create(double_cmp);
    avl_insert(&(double){1.9}, double_tree);
    avl_insert(&(double){0.7}, double_tree);
    avl_insert(&(double){5.6}, double_tree);
    avl_insert(&(double){4.2}, double_tree);
    avl_insert(&(double){3.4}, double_tree);
    avl_insert(&(double){2.9}, double_tree);

    // avl_insert(30, tree);
    // avl_insert(20, tree);
    // avl_insert(10, tree);
    // avl_insert(25, tree);
    // avl_insert(27, tree);
    // avl_insert(28, tree);
    // avl_insert(5, tree);
    // avl_insert(4, tree);

    // inorder_traverse(tree->root);
    // printf("\n");

    // avl_delete(50, tree);
    // inorder_traverse(tree->root);

    // printf("%d\n", tree->root->data);
    // bfs(tree);
    //

    inorder_traverse(double_tree->root, print_double);
    printf("\n");
    bfs(double_tree, print_double);

    nodes_destroy(tree->root);
    free(tree);
    nodes_destroy(double_tree->root);
    free(double_tree);

    return 0;
}
