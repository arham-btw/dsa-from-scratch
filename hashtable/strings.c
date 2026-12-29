#include <stdio.h>
#include <stdlib.h>

int main() {
    char name[] = "Arham";
    char anime[5] = "onee";
    char country[] = {'P', 'a', 'k', '\0'};
    char *baka = "hi";
    // baka[0] = 'g';
    name[0] = 'B';
    printf("%c", *baka);

    return 0;
}
