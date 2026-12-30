#ifndef GENERIC_AVL_H
#define GENERIC_AVL_H

#include <stdbool.h>

typedef int (*CompareFn)(const void *a, const void *b);
typedef void (*VisitFn)(void *);
typedef void (*FreeFn)(void *data);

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
    FreeFn free_fn;

} AVL;

Node *node_create(void *data);
AVL *avl_create(CompareFn cmp, FreeFn free_fn);
void avl_insert(void *val, AVL *tree);
void inorder_traverse(Node *root, VisitFn visit);
void avl_delete(void *val, AVL *tree);
bool avl_search(void *val, Node *root, CompareFn cmp);
Node *avl_min(Node *root);
Node *avl_max(Node *root);
int avl_height(Node *root);
void bfs(AVL *tree, VisitFn visit);
void avl_destroy(AVL *tree);

#endif
