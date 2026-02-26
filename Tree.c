#include "Tree.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Actor {
    char name[31];
    char **country;
    char **movies;
    int *year;
    int c_actor;
    int c_movies;
    int priority;
    struct Actor *pLeft;
    struct Actor *pRight;
};

Tree_Table_Actor* rotate_right(Tree_Table_Actor *y) {
    Tree_Table_Actor *x = y->pLeft;
    y->pLeft = x->pRight;
    x->pRight = y;
    return x;
}

Tree_Table_Actor* rotate_left(Tree_Table_Actor *x) {
    Tree_Table_Actor *y = x->pRight;
    x->pRight = y->pLeft;
    y->pLeft = x;
    return y;
}

Tree_Table_Actor *insert_actor(Tree_Table_Actor *root, char *name, char *country, int year) {
    if (root == NULL) {
        Tree_Table_Actor *actor = malloc(sizeof(Tree_Table_Actor));
        strcpy(actor->name, name);
        actor->country = malloc(sizeof(char *));
        actor->country[0] = malloc(strlen(country) + 1);
        strcpy(actor->country[0], country);
        actor->year = malloc(sizeof(int));
        actor->year[0] = year;
        actor->c_actor = 1;
        actor->movies = NULL;
        actor->c_movies = 0;
        actor->pLeft = NULL;
        actor->pRight = NULL;
        actor->priority = rand();
        return actor;
    }

    int cmp = strcmp(name, root->name);

    if (cmp < 0) {
        root->pLeft = insert_actor(root->pLeft, name, country, year);
        if (root->pLeft->priority > root->priority)
            root = rotate_right(root);
    }
    else if (cmp > 0) {
        root->pRight = insert_actor(root->pRight, name, country, year);
        if (root->pRight->priority > root->priority)
            root = rotate_left(root);
    }
    else {
        root->country = realloc(root->country, (root->c_actor + 1) * sizeof(char *));
        root->country[root->c_actor] = malloc(strlen(country) + 1);
        strcpy(root->country[root->c_actor], country);
        root->year = realloc(root->year, (root->c_actor + 1) * sizeof(int));
        root->year[root->c_actor] = year;
        root->c_actor++;
    }

    return root;
}

void add_movie(Tree_Table_Actor *root, char *actor_name, char *movie_name) {
    if (root == NULL)
        return;

    int cmp = strcmp(actor_name, root->name);

    if (cmp < 0)
        add_movie(root->pLeft, actor_name, movie_name);
    else if (cmp > 0)
        add_movie(root->pRight, actor_name, movie_name);
    else {
        root->movies = realloc(root->movies, (root->c_movies + 1) * sizeof(char *));
        root->movies[root->c_movies] = malloc(strlen(movie_name) + 1);
        strcpy(root->movies[root->c_movies], movie_name);
        root->c_movies++;
    }
}

void sql_query(Tree_Table_Actor *root) {
    if (root == NULL)
        return;

    sql_query(root->pLeft);

    for (int i = 0; i < root->c_movies; i++) {
        for (int j = 0; j < root->c_actor; j++) {
            printf("\"%s\" %d \"%s\" \"%s\" \"%s\"\n",
                   root->name,
                   root->year[j],
                   root->country[j],
                   root->name,
                   root->movies[i]);
        }
    }

    sql_query(root->pRight);
}

void free_actor(Tree_Table_Actor *root) {
    if (root == NULL)
        return;

    free_actor(root->pLeft);
    free_actor(root->pRight);

    for (int i = 0; i < root->c_actor; i++)
        free(root->country[i]);

    for (int i = 0; i < root->c_movies; i++)
        free(root->movies[i]);

    free(root->country);
    free(root->year);
    free(root->movies);
    free(root);
}
