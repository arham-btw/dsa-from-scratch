#ifndef DSA_BST_H
#define DSA_BST_H

#include <stdbool.h>

typedef struct BSTNode {
    struct BSTNode *left;
    struct BSTNode *right;
    int data;
} BSTNode;

typedef struct {
    BSTNode *root;
    int size;
} BST;

BST *bst_create(void);
void bst_insert(int val, BST *tree);
void bst_inorder(BSTNode *root);
void bst_delete(int val, BST *tree);
bool bst_search(int val, BSTNode *root);
BSTNode *bst_min(BSTNode *root);
BSTNode *bst_max(BSTNode *root);
int bst_height(BSTNode *root);
void bst_bfs(BST *tree);
void bst_destroy(BST *tree);

#endif /* DSA_BST_H */
