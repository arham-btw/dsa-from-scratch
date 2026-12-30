#include <dsa/treemap.h>
#include <dsa/generic_avl.h>
#include <stdlib.h>
#include <string.h>

typedef struct Entry {
    char *key;
    char *val;
} Entry;

struct TreeMap {
    AVL *tree;
};

static int entry_cmp(const void *a, const void *b) {
    const Entry *e1 = (const Entry *)a;
    const Entry *e2 = (const Entry *)b;
    return strcmp(e1->key, e2->key);
}

static void entry_free(void *data) {
    if (!data)
        return;
    Entry *e = (Entry *)data;
    free(e->key);
    free(e->val);
    free(e);
}

TreeMap *treemap_create(void) {
    TreeMap *map = calloc(1, sizeof(*map));
    if (!map)
        return NULL;

    map->tree = avl_create(entry_cmp, entry_free);
    if (!map->tree) {
        free(map);
        return NULL;
    }

    return map;
}

void treemap_destroy(TreeMap *map) {
    if (!map)
        return;

    avl_destroy(map->tree);
    free(map);
}

static Entry *entry_create(const char *key, const char *val) {
    if (!key || !val)
        return NULL;

    Entry *entry = calloc(1, sizeof(Entry));
    if (!entry)
        return NULL;

    size_t key_len = strlen(key) + 1;
    char *key_str = calloc(1, key_len);
    if (!key_str) {
        free(entry);
        return NULL;
    }

    size_t val_len = strlen(val) + 1;
    char *val_str = calloc(1, val_len);
    if (!val_str) {
        free(key_str);
        free(entry);
        return NULL;
    }

    memcpy(key_str, key, key_len);
    memcpy(val_str, val, val_len);

    entry->key = key_str;
    entry->val = val_str;

    return entry;
}

static Node *get(Node *root, const char *key) {
    if (!root || !key)
        return NULL;

    Entry *entry = (Entry *)root->data;
    int result = strcmp(key, entry->key);

    if (result < 0)
        return get(root->left, key);
    if (result > 0)
        return get(root->right, key);
    return root;
}

void treemap_insert(TreeMap *map, const char *key, const char *val) {
    if (!map || !key || !val)
        return;

    // Avoid allocating/leaking a duplicate Entry if the key already exists
    if (get(map->tree->root, key))
        return;

    Entry *entry = entry_create(key, val);
    if (!entry)
        return;

    avl_insert(entry, map->tree);
}

void treemap_delete(TreeMap *map, const char *key) {
    if (!map || !key)
        return;

    // Wrap key in a temporary Entry so entry_cmp gets two Entry * pointers
    Entry temp = {.key = (char *)key, .val = NULL};
    avl_delete(&temp, map->tree);
}

void treemap_update(TreeMap *map, const char *key, const char *new_val) {
    if (!map || !key || !new_val)
        return;

    Node *node = get(map->tree->root, key);
    if (!node)
        return;

    Entry *entry = (Entry *)node->data;
    size_t val_len = strlen(new_val) + 1;
    char *actual_val = calloc(1, val_len);
    if (!actual_val)
        return;

    memcpy(actual_val, new_val, val_len);
    free(entry->val);
    entry->val = actual_val;
}

const char *treemap_get(const TreeMap *map, const char *key) {
    if (!map || !key)
        return NULL;

    Node *node = get(map->tree->root, key);
    if (!node)
        return NULL;

    Entry *entry = (Entry *)node->data;
    return entry->val;
}
