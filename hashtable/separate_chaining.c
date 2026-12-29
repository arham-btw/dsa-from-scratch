#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *key;
    char *val;
    struct Node *next;
} Node;

typedef struct {
    size_t size;
    size_t capacity;
    Node **buckets;
} HashMap;

Node *node_create(char *key, char *val, Node *next) {
    Node *node = calloc(1, sizeof(Node));
    if (!node)
        return NULL;
    size_t key_size = 1;
    for (size_t i = 0; key[i] != '\0'; i++) {
        key_size++;
    }
    node->key = malloc(key_size);
    if (!node->key) {
        free(node);
        return NULL;
    }
    for (size_t i = 0; i < key_size; i++) {
        node->key[i] = key[i];
    }

    size_t val_size = 1;
    for (size_t i = 0; val[i] != '\0'; i++) {
        val_size++;
    }

    node->val = malloc(val_size);
    if (!node->val) {
        free(node->key);
        free(node);
        return NULL;
    }
    for (size_t i = 0; i < val_size; i++) {
        node->val[i] = val[i];
    }
    node->next = next;

    return node;
}

HashMap *hashmap_create(void) {
    HashMap *map = calloc(1, sizeof(HashMap));
    if (!map)
        return NULL;
    map->buckets = calloc(10, sizeof(Node *));
    if (!map->buckets) {
        free(map);
        return NULL;
    }
    map->capacity = 10;
    map->size = 0;

    return map;
}

size_t hash(const char *key, size_t capacity) {
    size_t hash = 0;
    for (size_t i = 0; key[i] != '\0'; i++) {
        hash = hash * 31 + (unsigned char)key[i];
    }
    return hash % capacity;
}

void resize(HashMap *map) {
    size_t new_capacity = map->capacity * 2;
    Node **new_arr = calloc(new_capacity, sizeof(Node *));
    if (!new_arr)
        return;

    for (size_t i = 0; i < map->capacity; i++) {
        Node *curr = map->buckets[i];
        while (curr != NULL) {
            Node *next = curr->next;
            size_t index = hash(curr->key, new_capacity);
            curr->next = new_arr[index];
            new_arr[index] = curr;
            curr = next;
        }
    }

    free(map->buckets);
    map->buckets = new_arr;
    map->capacity = new_capacity;
}

int string_cmp(const char *str1, const char *str2) {
    size_t i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i])
            return 0;
        i++;
    }
    return str1[i] == str2[i];
}

void hashmap_insert(char *key, char *val, HashMap *map) {
    float load_factor = (float)map->size / map->capacity;
    if (load_factor >= 0.75) {
        resize(map);
    }

    size_t index = hash(key, map->capacity);
    Node *curr = map->buckets[index];

    while (curr != NULL) {
        if (string_cmp(curr->key, key)) {
            if (string_cmp(curr->val, val))
                return;
            char *new_val = calloc(strlen(val) + 1, sizeof(char));
            if (!new_val)
                return;
            memcpy(new_val, val, strlen(val));
            free(curr->val);
            curr->val = new_val;
            return;
        }
        curr = curr->next;
    }

    Node *new_node = node_create(key, val, map->buckets[index]);
    if (new_node) {
        map->buckets[index] = new_node;
        map->size++;
    }
}

const char *hashmap_get(const char *key, HashMap *map) {
    size_t index = hash(key, map->capacity);
    Node *curr = map->buckets[index];

    while (curr != NULL) {
        if (string_cmp(curr->key, key)) {
            return curr->val;
        }
        curr = curr->next;
    }

    return NULL;
}

void hashmap_update(const char *key, const char *val, HashMap *map) {
    size_t index = hash(key, map->capacity);
    Node *curr = map->buckets[index];

    while (curr != NULL) {
        if (string_cmp(curr->key, key)) {
            if (string_cmp(curr->val, val)) {
                return;
            }

            char *new_val = calloc(strlen(val) + 1, sizeof(char));
            if (!new_val)
                return;
            memcpy(new_val, val, strlen(val));
            free(curr->val);
            curr->val = new_val;
            return;
        }
        curr = curr->next;
    }
}

void hashmap_delete(const char *key, HashMap *map) {
    size_t index = hash(key, map->capacity);
    Node *curr = map->buckets[index];

    Node *prev = NULL;

    while (curr != NULL) {
        if (string_cmp(curr->key, key)) {
            if (prev == NULL) {
                map->buckets[index] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr->key);
            free(curr->val);
            free(curr);
            map->size--;
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}

void hashmap_destroy(HashMap *map) {
    if (!map)
        return;
    for (size_t i = 0; i < map->capacity; i++) {

        Node *curr = map->buckets[i];

        while (curr != NULL) {
            Node *next = curr->next;
            free(curr->key);
            free(curr->val);
            free(curr);
            curr = next;
        }
    }
    free(map->buckets);
    free(map);
}

int main(void) {

    HashMap *map = hashmap_create();
    hashmap_insert("name", "Arham", map);
    const char *name = hashmap_get("name", map);
    *(name + 1) = 'x';
    name[0] = 'B';
    printf("My name is %s\n", name);
    printf("Name: %s", hashmap_get("name", map));
    // hashmap_update("name", "Joyboy", map);
    //
    // printf("Name: %s", hashmap_get("name", map));
    // hashmap_delete("name", map);
    //
    // printf("Name: %s", hashmap_get("name", map));
    hashmap_destroy(map);
    return 0;
}
