/* main_p3_etape3.c : partie 3, étape 3 — l'outil d'analyse, réglé par la ligne de commande (cible CMake p3_etape_3) (fichier fourni vide, à compléter)
   usage : p3_etape_3 fichier colonne [nombre_de_classes [fichier_svg]]
   exemple : p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg */
#include <stdio.h>
#include <stdlib.h>
#include "statistiques.h"

int main(int argc, char *argv[])
{
    int nb_classes;
    char *nom_svg;
    int n;
    double *valeurs;
    int *effectifs;
    double min, largeur;

    if (argc < 3)
    {
        printf("Usage : %s <fichier.csv> <colonne> [nb_classes] [fichier.svg]\n", argv[0]);
        return 1;
    }

    if (argc >= 4)
    {
        nb_classes = atoi(argv[3]);
    }
    else
    {
        nb_classes = 20;
    }

    if (argc >= 5)
    {
        nom_svg = argv[4];
    }
    else
    {
        nom_svg = "output/histogramme.svg";
    }

    valeurs = readColumn(argv[1], argv[2], &n);
    if (valeurs == NULL)
    {
        return 1;
    }

    displaySummary(valeurs, n);

    effectifs = computeHistogram(valeurs, n, nb_classes, &min, &largeur);
    displayHistogram(effectifs, nb_classes, min, largeur);
    histoToSVG(effectifs, nb_classes, min, largeur, argv[2], nom_svg);

    free(effectifs);
    free(valeurs);
    return 0;
}
#include "statistiques.h"
