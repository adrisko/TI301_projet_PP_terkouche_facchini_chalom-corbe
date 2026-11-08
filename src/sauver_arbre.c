//
// Created by flasque on 14/10/2026.
//

#include "sauver_arbre.h"
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void saveTree(t_arbre a, char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        return;
    }

    fprintf(f, "%.2f %.2f\n", a.pied->x, a.pied->y);

    t_queue q = createEmptyQueue();
    enqueue(&q, a.pied);

    while (!isEmptyQueue(q)) {
        t_rameau *r = dequeue(&q);

        for (int i = 0; i < r->nb_fils; i++) {
            t_rameau *fils = r->p_fils[i];
            fprintf(f, "%d %d %d %.2f %.2f %d %d\n",
                    fils->num, fils->saison, r->num,
                    fils->dir, fils->longueur, fils->gen, fils->etat);
            enqueue(&q, fils);
        }
    }

    fclose(f);
}