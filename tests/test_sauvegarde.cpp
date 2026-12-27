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