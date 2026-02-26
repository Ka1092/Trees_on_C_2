#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Tree.h"

int main(void) {
    srand(time(NULL));
    FILE* bfin = fopen("input.bin", "rb");
    FILE* bfout = fopen("output.bin", "wb");
    Tree* tree = NULL;
    int32_t* array = NULL;
    int32_t N;
    int32_t input;
    int32_t index = 0;

    fread(&N, sizeof(int32_t), 1, bfin);
    int32_t* shufle = (int32_t*)malloc(sizeof(int32_t) * N);

    for (int32_t i = 0; i < N; i++) {
        fread(&input, sizeof(int32_t), 1, bfin);
        shufle[i] = input;
    }

    int32_t j;
    for (int32_t i = N - 1; i > 0; i--) {
        j = rand() % (i + 1);

        int32_t tmp = shufle[i];
        shufle[i] = shufle[j];
        shufle[j] = tmp;
    }

    for (int32_t i = 0; i < N; i++) {
        tree = insert(tree, shufle[i]);
    }

    array = (int32_t*)malloc(sizeof(int32_t) * N);
    copy_tree_to_array(tree, array, &index);

    for (int32_t i = 0; i < index; i++) {
        fwrite(&array[i], sizeof(int32_t), 1, bfout);
    }

    free_tree(tree);
    fclose(bfin);
    fclose(bfout);
    return 0;
}