#include <iostream>
#include <string>
#include "../regles/Course.h"
#include "../regles/Sauvegarde.h"

void afficher(const Course& c) {
    for (int k = 5; k >= 0; k--) {
        int r = c.rangeeMoto() + k;
        std::cout << "| ";
        for (int v = 0; v < NB_VOIES; v++) {
            char symbole = '.';
            if (r >= 0 && c.rangee(r)[v] != Case::Libre) symbole = 'X';
            if (c.foule().collision(r, v)) symbole = 'P';
            if (k == 0 && v == c.voieMoto()) symbole = 'M';
            std::cout << symbole << " ";
        }
        std::cout << "|\n";
    }
}

int main() {
    Donnees d = Charger("sauvegarde.txt");
    std::cout << "Meilleur score : " << d.meilleurScore << "\n";
    std::cout << "Parties jouees : " << d.partiesJouees << "\n";

    Course c(d.partiesJouees + 1, 3);
    while (c.etat() == EtatPartie::EnCours) {
        afficher(c);
        std::cout << "Score " << c.score() << "  Abimees " << c.abimees()
                  << "  Frolements " << c.frolements() << "\n";
        std::cout << "g = gauche, d = droite, Entree = tout droit, q = quitter : ";
        std::string choix;
        if (!std::getline(std::cin, choix) || choix == "q") break;

        Commande commande = Commande::ToutDroit;
        if (choix == "g") commande = Commande::Gauche;
        if (choix == "d") commande = Commande::Droite;
        c.avancer(SECONDES_PAR_RANGEE, commande);
    }

    if (c.etat() == EtatPartie::Victoire) std::cout << "Victoire\n";
    if (c.etat() == EtatPartie::Defaite) std::cout << "Defaite\n";

    d.partiesJouees++;
    if (c.score() > d.meilleurScore) d.meilleurScore = c.score();
    if (!Enregistrer("sauvegarde.txt", d)) std::cout << "Erreur de sauvegarde\n";
    std::cout << "Score final : " << c.score() << "\n";
    return 0;
}