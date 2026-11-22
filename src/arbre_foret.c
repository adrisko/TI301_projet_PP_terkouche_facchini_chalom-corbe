/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière */

#include <stdlib.h>
#include "arbre_foret.h"
#include "croissance.h"
#include "croissance_lumiere.h"
#include "alea.h"

float clampDirection(float);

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

void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere)
{
    int i;
    int cote;
    float dir, u, longueur;
    double angle;    /* en double : on garde la précision du tirage */
    t_rameau *fils;

    b->p_fils = malloc(n * sizeof(t_rameau *));
    b->nb_fils = n;

    for (i = 0; i < n; i++)
    {
        if (i == 0)
        {
            dir = b->dir + randomBetween(-10.0, 10.0);
        }
        else
        {
            cote = randomInt(2);
            angle = randomBetween(30.0, 60.0);
            if (cote == 0)
                dir = b->dir - angle;
            else
                dir = b->dir + angle;
        }
        u = randomBetween(0.7, 1.3);
        longueur = (0.5 + 0.5 * lumiere) * u;

        dir = clampDirection(dir);
        fils = growBranch(&(a->step.arbre), b, a->step.saison, dir, longueur);
        b->p_fils[i] = fils;

        /* mise à jour des mesures avec le nouveau rameau */
        if (fils->gen > a->hauteur)
            a->hauteur = fils->gen;
        if (fils->y > a->cime)
            a->cime = fils->y;
        if (fils->x < a->xmin)
            a->xmin = fils->x;
        if (fils->x > a->xmax)
            a->xmax = fils->x;
    }

    /* b n'est plus un bourgeon, mais ses n fils en sont */
    a->nb_bourgeons = a->nb_bourgeons - 1 + n;
}

void growSeason(t_arbre_foret *a, double lumiere)
{
    t_queue nouvelle = createEmptyQueue();
    t_rameau *b;
    int n;
    int i;

    a->step.saison = a->step.saison + 1;

    while (!isEmptyQueue(a->step.bourgeons))
    {
        b = dequeue(&(a->step.bourgeons));

        if (canGrowInLight(lumiere))
        {
            n = howManyBranchesInLight(lumiere);
            growBudInLight(a, b, n, lumiere);
            for (i = 0; i < n; i++)
            {
                enqueue(&nouvelle, b->p_fils[i]);
            }
        }
        else
        {
            enqueue(&nouvelle, b);
        }
    }
    a->step.bourgeons = nouvelle;
}
