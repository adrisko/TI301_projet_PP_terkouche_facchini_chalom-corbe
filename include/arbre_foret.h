/* arbre_foret.h : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière */

#ifndef FORET_ARBRE_FORET_H
#define FORET_ARBRE_FORET_H

#include "arbre.h"
#include "croissance_step.h"

typedef struct s_arbre_foret {
    t_arbre_step step;      // l'arbre, sa file de bourgeons et sa saison
    int id;                 // numéro de l'arbre dans la forêt
    int hauteur;            // génération maximale
    float cime;             // altitude maximale d'une extrémité
    float xmin, xmax;       // positions x min et max d'une extrémité
    int nb_bourgeons;       // nombre de bourgeons
    int tronque;            // 1 si l'arbre ne pousse plus
} t_arbre_foret;

/* étape 1 : mesures récursives */
int countBranches(t_rameau *r);
int computeHeight(t_rameau *r);
float computeTop(t_rameau *r);
float computeXMin(t_rameau *r);
float computeXMax(t_rameau *r);
int countBuds(t_rameau *r);
void freeBranches(t_rameau *r);

/* étape 1 : créer et libérer un arbre de la forêt */
t_arbre_foret createForestTree(int id, float x, float y, int seed);
void freeForestTree(t_arbre_foret *a);

/* étape 3 : pousser avec une lumière donnée */
void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere);
void growSeason(t_arbre_foret *a, double lumiere);

#endif //FORET_ARBRE_FORET_H