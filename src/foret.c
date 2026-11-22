/* foret.c : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#include <math.h>
#include <stdlib.h>
#include "foret.h"
#include "alea.h"
#include "croissance_lumiere.h"

/* ---------------------------------------------------------------- code fourni */

int columnOf(t_foret *f, float x)
{
    // en C, -1 % 12 vaut -1 : on ramène le reste entre 0 et C - 1
    int c = (int) floorf(x) % f->C;

    if (c < 0)
    {
        c += f->C;
    }

    return c;
}

int rowOf(t_foret *f, float y)
{
    int r = (int) floorf(y);

    if (r >= f->HMAX)
    {
        r = f->HMAX - 1;
    }
    else if (r < 0)
    {
        r = 0;      // ne se produit pas (un fils est toujours plus haut que son parent) : simple précaution
    }

    return r;
}

/* ---------------------------------------------------------------- à compléter : vos fonctions, à partir d'ici */

t_foret createForest(int K, int E, int HMAX, double A, int P_max)
{
    t_foret f;
    int r, c;

    f.K = K;
    f.E = E;
    f.C = K * E;
    f.HMAX = HMAX;
    f.A = A;
    f.P_max = P_max;
    f.saison = 0;

    f.arbres = malloc(K * sizeof(t_arbre_foret));

    /* d'abord le tableau des HMAX rangées, puis chaque rangée de C cases */
    f.occupation = malloc(HMAX * sizeof(int *));
    f.lumiere = malloc(HMAX * sizeof(double *));
    for (r = 0; r < HMAX; r++)
    {
        f.occupation[r] = malloc(f.C * sizeof(int));
        f.lumiere[r] = malloc(f.C * sizeof(double));
        for (c = 0; c < f.C; c++)
        {
            f.occupation[r][c] = 0;
            f.lumiere[r][c] = 1.0;
        }
    }

    return f;
}

void addToGrid(t_foret *f, t_rameau *r)
{
    int rangee = rowOf(f, r->y);
    int colonne = columnOf(f, r->x);

    f->occupation[rangee][colonne] = f->occupation[rangee][colonne] + 1;
}

void addTreeToGrid(t_foret *f, t_rameau *r)
{
    int i;

    addToGrid(f, r);
    for (i = 0; i < r->nb_fils; i++)
    {
        addTreeToGrid(f, r->p_fils[i]);
    }
}

void computeLight(t_foret *f)
{
    int r, c, k;
    double lum;

    for (c = 0; c < f->C; c++)
    {
        lum = 1.0;
        /* on descend dans la colonne : une case reçoit la lumière laissée par les rangées au-dessus */
        for (r = f->HMAX - 1; r >= 0; r--)
        {
            f->lumiere[r][c] = lum;
            /* les extrémités de cette case font de l'ombre aux rangées en dessous */
            for (k = 0; k < f->occupation[r][c]; k++)
            {
                lum = lum * (1 - f->A);
            }
        }
    }
}

double getLight(t_foret *f, t_rameau *r)
{
    return f->lumiere[rowOf(f, r->y)][columnOf(f, r->x)];
}

void plantForest(t_foret *f, int seed, int identique)
{
    int i;
    float x, y;
    t_rameau *pied;

    /* l'arbre i est planté en x = i * E + E / 2, avec un pied d'altitude 1 */
    for (i = 0; i < f->K; i++)
    {
        x = i * f->E + f->E / 2.0;
        f->arbres[i] = createForestTree(i, x, 1, seed);
    }

    /* createTree a réinitialisé le hasard pour chaque arbre : une seule fois pour toute la forêt */
    randomInit(seed);

    /* altitude du pied tirée au hasard entre 0,5 et 1,5, de l'arbre 0 à l'arbre K - 1 */
    if (identique == 0)
    {
        for (i = 0; i < f->K; i++)
        {
            y = randomBetween(0.5, 1.5);
            pied = f->arbres[i].step.arbre.pied;
            pied->y = y;
            pied->longueur = y;
            f->arbres[i].cime = y;
        }
    }

    /* chaque pied est ajouté à la grille, à son altitude définitive */
    for (i = 0; i < f->K; i++)
    {
        addToGrid(f, f->arbres[i].step.arbre.pied);
    }
}

void growSeasonInForest(t_foret *f, t_arbre_foret *a)
{
    t_queue nouvelle;
    t_rameau *b;
    double lumiere;
    int n, i;

    /* la saison augmente même si l'arbre est tronqué */
    a->step.saison = a->step.saison + 1;

    /* un arbre tronqué ne pousse plus et ne fait aucun tirage */
    if (a->tronque == 1)
        return;

    nouvelle = createEmptyQueue();
    while (!isEmptyQueue(a->step.bourgeons))
    {
        b = dequeue(&(a->step.bourgeons));
        lumiere = getLight(f, b);    /* lumière de la case du bourgeon */

        if (canGrowInLight(lumiere))
        {
            n = howManyBranchesInLight(lumiere);
            growBudInLight(a, b, n, lumiere);
            for (i = 0; i < n; i++)
            {
                addToGrid(f, b->p_fils[i]);    /* chaque nouveau rameau est ajouté à la grille */
                enqueue(&nouvelle, b->p_fils[i]);
            }
        }
        else
        {
            enqueue(&nouvelle, b);
        }
    }
    a->step.bourgeons = nouvelle;

    /* un arbre qui a au moins P_max rameaux est tronqué */
    if (a->step.arbre.nb_rameaux >= f->P_max)
        a->tronque = 1;
}

void growForestSeason(t_foret *f)
{
    int k;

    /* temps 1 : éclairer, avec l'occupation du début de la saison */
    computeLight(f);

    /* temps 2 : pousser, de l'arbre 0 à l'arbre K - 1 */
    for (k = 0; k < f->K; k++)
    {
        growSeasonInForest(f, &(f->arbres[k]));
    }
    f->saison = f->saison + 1;
}

void simulateForest(t_foret *f, int S)
{
    int s;

    for (s = 0; s < S; s++)
    {
        growForestSeason(f);
    }
}

void freeForest(t_foret *f)
{
    int k, r;

    /* d'abord tous les arbres */
    for (k = 0; k < f->K; k++)
    {
        freeForestTree(&(f->arbres[k]));
    }
    free(f->arbres);

    /* puis chaque grille : les rangées d'abord, puis le tableau des pointeurs de rangées */
    for (r = 0; r < f->HMAX; r++)
    {
        free(f->occupation[r]);
        free(f->lumiere[r]);
    }
    free(f->occupation);
    free(f->lumiere);
}
