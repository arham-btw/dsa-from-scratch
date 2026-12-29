#include "generic_avl.h"
#include <stdio.h>
#include <stdlib.h>

static void print_string(void *data) { printf("%s ", (char *)data); }

static void print_double(void *data) { printf("%f ", *(double *)data); }

static int double_cmp(const void *a, const void *b) {
    if (*(double *)a > *(double *)b) {
        return 1;
    } else if (*(double *)a < *(double *)b) {
        return -1;
    } else {
        return 0;
    }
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
