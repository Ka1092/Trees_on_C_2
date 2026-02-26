#ifndef TREES_TREE_H
#define TREES_TREE_H

typedef struct Actor Tree_Table_Actor;

Tree_Table_Actor *rotate_right(Tree_Table_Actor *y);

Tree_Table_Actor *rotate_left(Tree_Table_Actor *x);

Tree_Table_Actor *insert_actor(Tree_Table_Actor *root, char *name, char *country, int year);

void add_movie(Tree_Table_Actor *root, char *actor_name, char *movie_name);

void sql_query(Tree_Table_Actor *root);

void free_actor(Tree_Table_Actor *root);

#endif
