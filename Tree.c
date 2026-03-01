#include <stddef.h>
#include <stdlib.h>

#include "Tree.h"

struct AVLTreeNode {
    int data;
    unsigned char height;
    struct AVLTreeNode *pleft;
    struct AVLTreeNode *pright;
};

struct AVLTree {
    struct AVLTreeNode *root;
};

static unsigned char height(const struct AVLTreeNode *node) {
    return node ? node->height : 0;
}

static unsigned char max_uc(const unsigned char a, const unsigned char b) {
    return a > b ? a : b;
}

static void update_height(struct AVLTreeNode *node) {
    if (!node) return;
    node->height = max_uc(height(node->pleft), height(node->pright)) + 1;
}

static int balance_factor(const struct AVLTreeNode *node) {
    return (int) (height(node->pright) - height(node->pleft));
}

static struct AVLTreeNode *new_node(int data) {
    struct AVLTreeNode *node = (struct AVLTreeNode *) malloc(sizeof(struct AVLTreeNode));
    node->data = data;
    node->height = 1;
    node->pleft = NULL;
    node->pright = NULL;
    return node;
}

static struct AVLTreeNode *rotate_left(struct AVLTreeNode *x) {
    struct AVLTreeNode *y = x->pright;
    x->pright = y->pleft;
    y->pleft = x;
    update_height(x);
    update_height(y);
    return y;
}

static struct AVLTreeNode *rotate_right(struct AVLTreeNode *y) {
    struct AVLTreeNode *x = y->pleft;
    y->pleft = x->pright;
    x->pright = y;
    update_height(y);
    update_height(x);
    return x;
}

static struct AVLTreeNode *balance(struct AVLTreeNode *node) {
    if (!node)
        return NULL;

    update_height(node);
    int b = balance_factor(node);

    if (b == 2) {
        if (balance_factor(node->pright) < 0) {
            node->pright = rotate_right(node->pright);
        }
        return rotate_left(node);
    }
    if (b == -2) {
        if (balance_factor(node->pleft) > 0) {
            node->pleft = rotate_left(node->pleft);
        }
        return rotate_right(node);
    }
    return node;
}

static struct AVLTreeNode *insert(struct AVLTreeNode *node, int data, int *inserted) {
    if (!node) {
        *inserted = 1;
        return new_node(data);
    }

    if (data < node->data)
        node->pleft = insert(node->pleft, data, inserted);
    else if (data > node->data)
        node->pright = insert(node->pright, data, inserted);
    else {
        *inserted = 0;
        return node;
    }

    return balance(node);
}

static struct AVLTreeNode *find_min(struct AVLTreeNode *node) {
    return node->pleft ? find_min(node->pleft) : node;
}

static struct AVLTreeNode *delete_node(struct AVLTreeNode *node, int x, int *removed) {
    if (!node)
        return NULL;

    if (node->data > x) {
        node->pleft = delete_node(node->pleft, x, removed);
    } else if (node->data < x) {
        node->pright = delete_node(node->pright, x, removed);
    } else {
        *removed = 1;

        struct AVLTreeNode *l = node->pleft;
        struct AVLTreeNode *r = node->pright;

        if (!r) {
            free(node);
            return l;
        }

        struct AVLTreeNode *g = find_min(r);
        node->data = g->data;
        node->pright = delete_node(node->pright, g->data, removed);
    }

    return balance(node);
}

static struct AVLTreeNode *lower(struct AVLTreeNode *node, int x) {
    struct AVLTreeNode *out = NULL;
    while (node) {
        if (node->data >= x) {
            out = node;
            node = node->pleft;
        } else {
            node = node->pright;
        }
    }
    return out;
}

struct AVLTree* avl_init(void) {
    struct AVLTree* tree = (struct AVLTree*) malloc(sizeof(struct AVLTree));
    tree->root = NULL;
    return tree;
}

int avl_add(struct AVLTree *tree, int x) {
    int inserted = 0;
    tree->root = insert(tree->root, x, &inserted);
    return inserted;
}

int avl_remove(struct AVLTree *tree, int x) {
    int removed = 0;
    tree->root = delete_node(tree->root, x, &removed);
    return removed;
}

int avl_lower(const struct AVLTree *tree, int x, int *out) {
    struct AVLTreeNode *node = lower(tree->root, x);
    if (!node)
        return 0;
    *out = node->data;
    return 1;
}

static void free_tree(struct AVLTreeNode *node) {
    if (!node)
        return;
    free_tree(node->pleft);
    free_tree(node->pright);
    free(node);
}

void avl_destroy(struct AVLTree *tree) {
    free_tree(tree->root);
    tree->root = NULL;
}
