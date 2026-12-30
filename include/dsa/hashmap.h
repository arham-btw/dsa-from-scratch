#ifndef DSA_HASHMAP_H
#define DSA_HASHMAP_H

typedef struct HashMap HashMap;

HashMap *hashmap_create(void);
void hashmap_insert(const char *key, const char *val, HashMap *map);
const char *hashmap_get(const char *key, const HashMap *map);
void hashmap_update(const char *key, const char *val, HashMap *map);
void hashmap_delete(const char *key, HashMap *map);
void hashmap_destroy(HashMap *map);

#endif /* DSA_HASHMAP_H */
