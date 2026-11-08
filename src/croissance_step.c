//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"

t_arbre_step createTreeStep(float x, float y, int seed) {
    t_arbre_step as;
    as.arbre = createTree(x, y, seed);
    as.bourgeons = createEmptyQueue();
    enqueue(&(as.bourgeons), as.arbre.pied);
    as.saison = 0;
    return as;
}

void growTreeStep(t_arbre_step *a_step) {
    a_step->saison += 1;
    t_queue G = createEmptyQueue();

    while (!isEmptyQueue(a_step->bourgeons)) {
        t_rameau *b = dequeue(&(a_step->bourgeons));

        if (canGrow(95.0)) {
            int n = howManyBranches(70.0, 25.0);
            growBud(&(a_step->arbre), b, n, a_step->saison);

            for (int i = 0; i < n; i++) {
                enqueue(&G, b->p_fils[i]);
            }
        } else {
            enqueue(&G, b);
        }
    }
    a_step->bourgeons = G;
}

void clearBuds(t_arbre_step *a_step) {
    while (!isEmptyQueue(a_step->bourgeons)) {
        dequeue(&(a_step->bourgeons));
    }
}