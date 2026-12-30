#ifndef DSA_TREEMAP_H
#define DSA_TREEMAP_H

typedef struct TreeMap TreeMap;

TreeMap *treemap_create(void);
void treemap_destroy(TreeMap *map);
void treemap_insert(TreeMap *map, const char *key, const char *val);
void treemap_delete(TreeMap *map, const char *key);
void treemap_update(TreeMap *map, const char *key, const char *new_val);
const char *treemap_get(const TreeMap *map, const char *key);

#endif /* DSA_TREEMAP_H */
