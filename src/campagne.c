#include <stdio.h>
#include <string.h>
#include <time.h>
#include "campagne.h"
#include "foret.h"

t_campagne createCampaign(void)
{
    t_campagne c;

    c.K = 50;
    c.E = 3;
    c.A = 0.25;
    c.S = 120;
    c.R = 1;
    c.graine = 1;
    c.identique = 0;
    strcpy(c.sortie, "output/campagne");

    return c;
}

int runCampaign(t_campagne c)
{
    char nom_arbres[LONGUEUR_NOM + 20];
    char nom_forets[LONGUEUR_NOM + 20];
    FILE *f_arbres;
    FILE *f_forets;
    clock_t debut;
    double duree;
    int r, k;
    t_foret f;
    t_arbre_foret *a;
    int total_rameaux;
    double somme_cime, somme_ext;
    double extension;

    sprintf(nom_arbres, "%s_arbres.csv", c.sortie);
    sprintf(nom_forets, "%s_forets.csv", c.sortie);

    f_arbres = fopen(nom_arbres, "wt");
    if (f_arbres == NULL)
    {
        perror("Impossible de creer le fichier des arbres");
        return 0;
    }

    f_forets = fopen(nom_forets, "wt");
    if (f_forets == NULL)
    {
        perror("Impossible de creer le fichier des forets");
        fclose(f_arbres);
        return 0;
    }

    fprintf(f_arbres, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, HMAX_CAMPAGNE, P_MAX);
    fprintf(f_arbres, "foret;arbre;rameaux;hauteur;cime;extension;tronque\n");

    fprintf(f_forets, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, HMAX_CAMPAGNE, P_MAX);
    fprintf(f_forets, "foret;rameaux;cime_moy;extension_moy\n");

    debut = clock();

    for (r = 0; r < c.R; r++)
    {
        f = createForest(c.K, c.E, HMAX_CAMPAGNE, c.A, P_MAX);
        plantForest(&f, c.graine + r, c.identique);
        simulateForest(&f, c.S);

        total_rameaux = 0;
        somme_cime = 0.0;
        somme_ext = 0.0;

        for (k = 0; k < c.K; k++)
        {
            a = &(f.arbres[k]);
            extension = a->xmax - a->xmin;

            fprintf(f_arbres, "%d;%d;%d;%d;%.3f;%.3f;%d\n",
                    r, a->id, a->step.arbre.nb_rameaux, a->hauteur, a->cime, extension, a->tronque);

            total_rameaux = total_rameaux + a->step.arbre.nb_rameaux;
            somme_cime = somme_cime + a->cime;
            somme_ext = somme_ext + extension;
        }

        fprintf(f_forets, "%d;%d;%.4f;%.4f\n",
                r, total_rameaux, somme_cime / c.K, somme_ext / c.K);

        printf("Foret %d (graine %d) : %d rameaux, cime moyenne %.4f, extension moyenne %.4f\n",
               r, c.graine + r, total_rameaux, somme_cime / c.K, somme_ext / c.K);

        freeForest(&f);
    }

    fclose(f_arbres);
    fclose(f_forets);

    duree = (double)(clock() - debut) / CLOCKS_PER_SEC;
    printf("Campagne terminee en %.3f s\n", duree);

    return 1;
}