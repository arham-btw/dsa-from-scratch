#include <dsa/int_avl.h>

int main(void) {
    IntAVL *tree = int_avl_create();
    if (!tree)
        return 1;

    int_avl_insert(30, tree);
    int_avl_insert(20, tree);
    int_avl_insert(10, tree);
    int_avl_insert(25, tree);
    int_avl_insert(27, tree);
    int_avl_insert(28, tree);
    int_avl_insert(5, tree);
    int_avl_insert(4, tree);

    int_avl_bfs(tree);
    int_avl_destroy(tree);
    return 0;
}
