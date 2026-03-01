#include <stdio.h>
#include <string.h>

#include "Tree.h"

int main(void) {
    int N, x, lower;
    char cmd[10];
    struct AVLTree* tree = avl_init();

    scanf("%d", &N);
    for (int i = 0; i < N; i++) {
        scanf("%9s", cmd);

        if (strcmp(cmd, "add") == 0) {
            scanf("%d", &x);
            printf("%s\n", avl_add(tree, x) ? "added" : "dupe");
        }
        else if (strcmp(cmd, "remove") == 0) {
            scanf("%d", &x);
            printf("%s\n", avl_remove(tree, x) ? "removed" : "miss");
        }
        else if (strcmp(cmd, "lower") == 0) {
            scanf("%d", &x);
            if (avl_lower(tree, x, &lower))
                printf("%d\n", lower);
            else
                printf("###\n");
        }
    }

    avl_destroy(tree);
    return 0;
}