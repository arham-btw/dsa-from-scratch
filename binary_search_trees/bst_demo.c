#include <dsa/bst.h>
#include <stdio.h>

int main(void) {
    BST *tree = bst_create();
    if (!tree)
        return 1;

    bst_insert(50, tree);
    bst_insert(42, tree);
    bst_insert(58, tree);
    bst_insert(39, tree);
    bst_insert(63, tree);
    bst_insert(71, tree);
    bst_insert(29, tree);
    bst_insert(17, tree);
    bst_insert(79, tree);

    bst_inorder(tree->root);
    printf("\n%d\n", tree->root->data);
    bst_bfs(tree);

    bst_destroy(tree);
    return 0;
}
