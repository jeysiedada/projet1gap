#include <iostream>
#include "../regles/Chaussee.h"

bool routePassable(Chaussee& c, int nbRangees) {
    std::array<bool, NB_VOIES> atteignable{};
    atteignable[1] = true;   // la moto part de la voie 1

    for (int i = 0; i < nbRangees; i++) {
        Rangee r = c.tirerRangee();
        std::array<bool, NB_VOIES> suivant{};
        bool aucune = true;

        for (int w = 0; w < NB_VOIES; w++) {
            if (r[w] != Case::Libre) continue;
            for (int v = w - 1; v <= w + 1; v++) {
                if (v >= 0 && v < NB_VOIES && atteignable[v]) suivant[w] = true;
            }
            if (suivant[w]) aucune = false;
        }
        if (aucune) return false;
        atteignable = suivant;
    }
    return true;
}

int main() {
    int echecs = 0;
    for (unsigned graine = 1; graine <= 1000; graine++) {
        Chaussee c(graine);
        if (!routePassable(c, 200)) echecs++;
    }
    std::cout << "Routes testees : 1000, echecs : " << echecs << "\n";
    return echecs == 0 ? 0 : 1;
}