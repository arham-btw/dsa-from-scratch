#include <dsa/generic_avl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *cms_id;
    char *class;
} Student;
static void print_string(void *data) { printf("%s ", (char *)data); }

static void print_student(void *data) {
    Student value = *(Student *)data;
    printf("Name: %s, CMS: %s, Class: %s\n", value.name, value.cms_id, value.class);
}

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

static int student_cmp(const void *a, const void *b) {
    const Student *s1 = (Student *)a;
    const Student *s2 = (Student *)b;

    return string_cmp(s1->cms_id, s2->cms_id);
}

static void student_free(void *data) {
    if (!data)
        return;

    Student *s = (Student *)data;
    free(s->class);
    free(s->cms_id);
    free(s->name);
    free(s);
}

int main(void) {
    // AVL *tree = avl_create(string_cmp);
    // avl_insert("arham", tree);
    // avl_insert("ahmed", tree);
    // avl_insert("anas", tree);
    // avl_insert("ahsan", tree);
    // avl_insert("ali", tree);
    // avl_insert("aaftab", tree);
    // avl_insert("asghar", tree);
    //
    // AVL *double_tree = avl_create(double_cmp);
    // avl_insert(&(double){1.9}, double_tree);
    // avl_insert(&(double){0.7}, double_tree);
    // avl_insert(&(double){5.6}, double_tree);
    // avl_insert(&(double){4.2}, double_tree);
    // avl_insert(&(double){3.4}, double_tree);
    // avl_insert(&(double){2.9}, double_tree);

    AVL *student_tree = avl_create(student_cmp, NULL);
    char *name = "arham";
    char *arham_name = malloc(strlen(name) + 1);
    memcpy(arham_name, name, strlen(name) + 1);

    Student std1 = {arham_name, "023-25-0020", "bs-cs-e"};
    Student std2 = {"mourif", "023-25-0090", "bs-cs-e"};
    Student std3 = {"daniyal", "023-25-0010", "bs-cs-e"};
    Student std4 = {"zaryab", "023-25-0030", "bs-cs-e"};
    Student std5 = {"taha", "023-25-0050", "bs-cs-e"};

    avl_insert(&std1, student_tree);
    avl_insert(&std2, student_tree);
    avl_insert(&std3, student_tree);
    avl_insert(&std4, student_tree);
    avl_insert(&std5, student_tree);

    bfs(student_tree, print_student);
    avl_destroy(student_tree);
    free(arham_name);

    return 0;
}
