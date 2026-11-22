#include <stdio.h>
#include <stdlib.h>
#include "foret.h"
#include "sauver_foret.h"
#include "campagne.h"

int main(void)
{
    t_foret f;
    t_campagne c;

    f = createForest(20, 3, 25, 0.25, 120);
    plantForest(&f, 101, 0);
    saveForest(&f, "output/soutenance_foret.txt");
    freeForest(&f);

    c = createCampaign();
    c.R = 10;
    c.S = 20;
    runCampaign(c);

    return 0;
}