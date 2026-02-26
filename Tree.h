#ifndef TREES_TREE_H
#define TREES_TREE_H
#include <stdint.h>

typedef struct Node Tree;

Tree* insert(Tree* root, int32_t data);
void copy_tree_to_array(Tree* root, int32_t* array, int32_t* index);
void free_tree(Tree *root);

#endif