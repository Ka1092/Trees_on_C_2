#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Tree.h"

int main(void) {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    srand(130307);
    int N;
    char line[100];
    char name[31];
    char movie_name[21];
    char country[11];
    short year;
    Tree_Table_Actor *actor_dt = NULL;

    scanf("%d", &N);
    getchar();

    for (int i = 0; i < N; i++) {
        fgets(line, sizeof(line), stdin);

        sscanf(line, "\"%30[^\"]\" %hd \"%10[^\"]\"",
               name,
               &year,
               country);

        actor_dt = insert_actor(actor_dt, name, country, year);
    }

    scanf("%d", &N);
    getchar();
    for (int i = 0; i < N; i++) {
        fgets(line, sizeof(line), stdin);

        sscanf(line, "\"%30[^\"]\" \"%20[^\"]\"",
               name,
               movie_name);

        add_movie(actor_dt, name, movie_name);
    }
    sql_query(actor_dt);
    return 0;
}
