/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière */

#include <stdlib.h>
#include "arbre_foret.h"

int countBranches(t_rameau *r)
{
    int total = 1;
    int i;

    for (i = 0; i < r->nb_fils; i++)
    {
        total = total + countBranches(r->p_fils[i]);
    }
    return total;
}

int computeHeight(t_rameau *r)
{
    int hmax = r->gen;
    int h;
    int i;

    for (i = 0; i < r->nb_fils; i++)
    {
        h = computeHeight(r->p_fils[i]);
        if (h > hmax)
            hmax = h;
    }
    return hmax;
}

int countBuds(t_rameau *r)
{
    int total = 0;
    int i;

    if (r->nb_fils == 0)
        return 1;

    for (i = 0; i < r->nb_fils; i++)
    {
        total = total + countBuds(r->p_fils[i]);
    }
    return total;
}