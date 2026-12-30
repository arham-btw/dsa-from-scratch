#include <dsa/int_avl.h>
#include <dsa/queue.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static IntAVLNode *int_avl_node_create(int data) {
    IntAVLNode *node = calloc(1, sizeof(IntAVLNode));
    if (!node)
        return NULL;

    node->left = NULL;
    node->right = NULL;
    node->data = data;
    node->height = 1;

    return node;
}

IntAVL *int_avl_create(void) {
    IntAVL *avl = calloc(1, sizeof(IntAVL));
    if (!avl)
        return NULL;

    avl->root = NULL;
    avl->size = 0;

    return avl;
}

static int max_int(int a, int b) { return a > b ? a : b; }

static int get_height(IntAVLNode *n) { return n ? n->height : 0; }

static void update_height(IntAVLNode *n) {
    if (!n)
        return;
    n->height = 1 + max_int(get_height(n->left), get_height(n->right));
}

static int get_balance(IntAVLNode *n) { return n ? get_height(n->left) - get_height(n->right) : 0; }

static IntAVLNode *rotate_right(IntAVLNode *y) {
    if (!y || !y->left)
        return y;
    IntAVLNode *x = y->left;
    IntAVLNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    update_height(y);
    update_height(x);

    return x;
}

static IntAVLNode *rotate_left(IntAVLNode *x) {
    if (!x || !x->right)
        return x;

    IntAVLNode *y = x->right;
    IntAVLNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    update_height(x);
    update_height(y);

    return y;
}

static IntAVLNode *rebalance(IntAVLNode *node) {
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

static IntAVLNode *insert(int val, IntAVLNode *root, bool *inserted) {
    if (root == NULL) {
        IntAVLNode *node = int_avl_node_create(val);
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

void int_avl_insert(int val, IntAVL *tree) {
    bool inserted = false;
    tree->root = insert(val, tree->root, &inserted);
    if (inserted) {
        tree->size++;
    }
}

void int_avl_inorder(IntAVLNode *root) {
    if (root == NULL)
        return;

    int_avl_inorder(root->left);
    printf("%d ", root->data);
    int_avl_inorder(root->right);
}

static void int_avl_nodes_destroy(IntAVLNode *root) {
    if (!root)
        return;

    int_avl_nodes_destroy(root->left);
    int_avl_nodes_destroy(root->right);
    free(root);
}

static IntAVLNode *delete(int val, IntAVLNode *root, bool *deleted) {
    if (root == NULL)
        return NULL;

    if (root->data == val) {
        if (root->left != NULL && root->right != NULL) {
            IntAVLNode *curr = root->right;
            while (curr->left != NULL) {
                curr = curr->left;
            }
            root->data = curr->data;
            root->right = delete(curr->data, root->right, deleted);
            update_height(root);
            return rebalance(root);
        }

        if (root->left != NULL) {
            IntAVLNode *temp = root->left;
            free(root);
            *deleted = true;
            return temp;
        }

        if (root->right != NULL) {
            IntAVLNode *temp = root->right;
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

void int_avl_delete(int val, IntAVL *tree) {
    bool deleted = false;
    tree->root = delete(val, tree->root, &deleted);
    if (deleted)
        tree->size--;
}

bool int_avl_search(int val, IntAVLNode *root) {
    if (root == NULL)
        return false;

    if (val < root->data) {
        return int_avl_search(val, root->left);
    }

    if (val > root->data) {
        return int_avl_search(val, root->right);
    }

    return true;
}

IntAVLNode *int_avl_min(IntAVLNode *root) {
    if (root == NULL)
        return NULL;
    IntAVLNode *curr = root;
    while (curr->left != NULL) {
        curr = curr->left;
    }

    return curr;
}

IntAVLNode *int_avl_max(IntAVLNode *root) {
    if (root == NULL)
        return NULL;
    IntAVLNode *curr = root;
    while (curr->right != NULL) {
        curr = curr->right;
    }

    return curr;
}

int int_avl_height(IntAVLNode *root) {
    if (root == NULL) {
        return -1; // Use -1 if counting edges (leaf = 0), or 0 if counting nodes (leaf = 1)
    }

    int left_h = int_avl_height(root->left);
    int right_h = int_avl_height(root->right);

    return 1 + (left_h > right_h ? left_h : right_h);
}

void int_avl_bfs(IntAVL *tree) {
    if (!tree || !tree->root)
        return;

    Queue *q = queue_create(tree->size);
    if (!q)
        return;

    enqueue(q, tree->root);
    while (q->size > 0) {
        IntAVLNode *curr = (IntAVLNode *)dequeue(q);
        printf("%d ", curr->data);
        if (curr->left != NULL)
            enqueue(q, curr->left);
        if (curr->right != NULL)
            enqueue(q, curr->right);
    }
    free(q);

    printf("\n");
}


void int_avl_destroy(IntAVL *tree) {
    if (!tree)
        return;

    int_avl_nodes_destroy(tree->root);
    free(tree);
}
