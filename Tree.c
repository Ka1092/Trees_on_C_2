#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "Tree.h"

struct Node {
    int32_t data;
    int32_t c_copies;
    struct Node *pLeft;
    struct Node *pRight;
};

Tree *insert(Tree *root, int32_t data) {
    if (root == NULL) {
        Tree *node = malloc(sizeof(Tree));
        node->data = data;
        node->c_copies = 1;
        node->pLeft = NULL;
        node->pRight = NULL;
        return node;
    }

    if (data < root->data) {
        root->pLeft = insert(root->pLeft, data);
    } else if (data > root->data) {
        root->pRight = insert(root->pRight, data);
    }
    else {
        root->c_copies++;
    }

    return root;
}

void copy_tree_to_array(Tree* root, int32_t* array, int32_t* index) {
    if (root == NULL) {
        return;
    }
    copy_tree_to_array(root->pLeft, array, index);
    for (int32_t i = 0; i < root->c_copies; i++) {
        array[*index]=root->data;
        *index=*index+1;
    }
    copy_tree_to_array(root->pRight, array, index);
}

void free_tree(Tree *tree) {
    if (tree == NULL)
        return;
    free_tree(tree->pLeft);
    free_tree(tree->pRight);
    free(tree);
}