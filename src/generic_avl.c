#include <dsa/generic_avl.h>
#include <dsa/queue.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Lifecycle (create / destroy) --- */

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

AVL *avl_create(CompareFn cmp, FreeFn free_fn) {
    AVL *avl = calloc(1, sizeof(AVL));
    if (!avl)
        return NULL;

    avl->root = NULL;
    avl->size = 0;
    avl->cmp = cmp;
    avl->free_fn = free_fn;

    return avl;
}

static void nodes_destroy(Node *root, FreeFn free_fn) {
    if (!root)
        return;

    nodes_destroy(root->left, free_fn);
    nodes_destroy(root->right, free_fn);

    if (free_fn)
        free_fn(root->data);

    free(root);
}

void avl_destroy(AVL *tree) {
    if (!tree)
        return;

    nodes_destroy(tree->root, tree->free_fn);
    free(tree);
}

/* --- Internal helpers (height, balance, rotations) --- */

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

/* --- Core operations (insert / delete / search) --- */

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

static Node *delete(void *val, Node *root, CompareFn cmp, FreeFn free_fn, bool *deleted) {
    if (root == NULL)
        return NULL;

    int c = cmp(val, root->data);
    if (c == 0) {
        if (root->left != NULL && root->right != NULL) {
            Node *curr = root->right;
            while (curr->left != NULL) {
                curr = curr->left;
            }
            if (free_fn)
                free_fn(root->data);
            root->data = curr->data;
            root->right = delete(curr->data, root->right, cmp, NULL, deleted);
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
        if (free_fn)
            free_fn(root->data);

        free(root);
        *deleted = true;
        return NULL;
    }

    if (c < 0) {
        root->left = delete(val, root->left, cmp, free_fn, deleted);
    }

    if (c > 0) {
        root->right = delete(val, root->right, cmp, free_fn, deleted);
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

void avl_delete(void *val, AVL *tree) {
    bool deleted = false;
    tree->root = delete(val, tree->root, tree->cmp, tree->free_fn, &deleted);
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

/* --- Traversals (inorder / bfs) --- */

void bfs(AVL *tree, VisitFn visit) {
    if (!tree || !tree->root || !visit)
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

void inorder_traverse(Node *root, VisitFn visit) {
    if (!root || !visit)
        return;

    inorder_traverse(root->left, visit);
    visit(root->data);
    inorder_traverse(root->right, visit);
}
