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
float computeTop(t_rameau *r)
{
    float ymax = r->y;
    float y;
    int i;

    for (i = 0; i < r->nb_fils; i++)
    {
        y = computeTop(r->p_fils[i]);
        if (y > ymax)
            ymax = y;
    }
    return ymax;
}

float computeXMin(t_rameau *r)
{
    float xmin = r->x;
    float x;
    int i;

    for (i = 0; i < r->nb_fils; i++)
    {
        x = computeXMin(r->p_fils[i]);
        if (x < xmin)
            xmin = x;
    }
    return xmin;
}

float computeXMax(t_rameau *r)
{
    float xmax = r->x;
    float x;
    int i;

    for (i = 0; i < r->nb_fils; i++)
    {
        x = computeXMax(r->p_fils[i]);
        if (x > xmax)
            xmax = x;
    }
    return xmax;
}

void freeBranches(t_rameau *r)
{
    int i;

    for (i = 0; i < r->nb_fils; i++)
    {
        freeBranches(r->p_fils[i]);
    }
    free(r->p_fils);
    free(r);
}

t_arbre_foret createForestTree(int id, float x, float y, int seed)
{
    t_arbre_foret a;

    a.step = createTreeStep(x, y, seed);
    a.id = id;
    a.hauteur = 0;
    a.cime = y;
    a.xmin = x;
    a.xmax = x;
    a.nb_bourgeons = 1;
    a.tronque = 0;

    return a;
}

void freeForestTree(t_arbre_foret *a)
{
    clearBuds(&(a->step));
    freeBranches(a->step.arbre.pied);
    a->step.arbre.pied = NULL;
}
