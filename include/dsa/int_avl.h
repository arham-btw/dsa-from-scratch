#ifndef DSA_INT_AVL_H
#define DSA_INT_AVL_H

#include <stdbool.h>

typedef struct IntAVLNode {
    struct IntAVLNode *left;
    struct IntAVLNode *right;
    int height;
    int data;
} IntAVLNode;

typedef struct {
    IntAVLNode *root;
    int size;
} IntAVL;

IntAVL *int_avl_create(void);
void int_avl_insert(int val, IntAVL *tree);
void int_avl_inorder(IntAVLNode *root);
void int_avl_delete(int val, IntAVL *tree);
bool int_avl_search(int val, IntAVLNode *root);
IntAVLNode *int_avl_min(IntAVLNode *root);
IntAVLNode *int_avl_max(IntAVLNode *root);
int int_avl_height(IntAVLNode *root);
void int_avl_bfs(IntAVL *tree);
void int_avl_destroy(IntAVL *tree);

#endif /* DSA_INT_AVL_H */
