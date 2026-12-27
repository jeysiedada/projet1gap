#include <iostream>
#include "../regles/Sauvegarde.h"

int main() {
    Donnees ecrit{1200, 7};
    if (!Enregistrer("test_save.txt", ecrit)) {
        std::cout << "ECHEC : ecriture\n";
        return 1;
    }
    Donnees lu = Charger("test_save.txt");
    if (lu.meilleurScore != 1200 || lu.partiesJouees != 7) {
        std::cout << "ECHEC : relecture\n";
        return 1;
    }
    Donnees defaut = Charger("fichier_absent.txt");
    if (defaut.meilleurScore != 0 || defaut.partiesJouees != 0) {
        std::cout << "ECHEC : valeurs par defaut\n";
        return 1;
    }
    std::cout << "Sauvegarde : OK\n";
    return 0;
}
#include "../regles/Sauvegarde.h"
#include <cstdio>
#include <fstream>
#include <iostream>

static int echecs = 0;
static void verifier(bool ok, const char* nom) {
    std::cout << (ok ? "OK    " : "ECHEC ") << nom << '\n';
    if (!ok) ++echecs;
}

int main() {
    const char* chemin = "test_sauvegarde.txt";
    std::remove(chemin);
    verifier(charger(chemin).meilleurScore == 0, "fichier absent : defauts");

    verifier(enregistrer(chemin, {1250, 35, false}), "ecriture");
    Donnees d = charger(chemin);
    verifier(d.meilleurScore == 1250 && d.volume == 35 && !d.sonActif, "relecture");

    verifier(enregistrer(chemin, {2000, 35, false}), "remplacement");
    verifier(charger(chemin).meilleurScore == 2000, "nouveau score relu");

    std::ofstream(chemin) << "n'importe quoi\nvolume=999\nmeilleurScore=abc\n";
    d = charger(chemin);
    verifier(d.meilleurScore == 0 && d.volume == 80, "fichier abime : defauts");

    std::remove(chemin);
    return echecs == 0 ? 0 : 1;
}
