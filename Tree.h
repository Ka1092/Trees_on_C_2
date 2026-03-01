#ifndef TREES_TREE_H
#define TREES_TREE_H

typedef struct AVLTreeNode Node;

typedef struct AVLTree Tree;

static unsigned char height(const struct AVLTreeNode *node);

static unsigned char max_uc(unsigned char a, unsigned char b);

static void update_height(struct AVLTreeNode *node);

static int balance_factor(const struct AVLTreeNode *node);

static struct AVLTreeNode *new_node(int data);

static struct AVLTreeNode *rotate_left(struct AVLTreeNode *x);

static struct AVLTreeNode *rotate_right(struct AVLTreeNode *y);

static struct AVLTreeNode *balance(struct AVLTreeNode *node);

static struct AVLTreeNode *insert(struct AVLTreeNode *node, int data, int *inserted);

static struct AVLTreeNode *find_min(struct AVLTreeNode *node);

static struct AVLTreeNode *delete_node(struct AVLTreeNode *node, int x, int *removed);

static struct AVLTreeNode *lower(struct AVLTreeNode *node, int x);

struct AVLTree* avl_init(void);

int avl_add(struct AVLTree *tree, int x);

int avl_remove(struct AVLTree *tree, int x);

int avl_lower(const struct AVLTree *tree, int x, int *out);

static void free_tree(struct AVLTreeNode *node);

void avl_destroy(struct AVLTree *tree);
#endif
