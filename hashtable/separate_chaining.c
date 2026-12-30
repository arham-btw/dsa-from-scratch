#include <dsa/hashmap.h>
#include <stdio.h>

int main(void) {
    HashMap *map = hashmap_create();
    if (!map)
        return 1;

    hashmap_insert("name", "Arham", map);
    printf("Name: %s\n", hashmap_get("name", map));

    hashmap_update("name", "Joyboy", map);
    printf("Updated name: %s\n", hashmap_get("name", map));

    hashmap_destroy(map);
    return 0;
}
