#include <iostream>
#include "../regles/Passant.h"

int main() {
    int echecs = 0;
    auto verifier = [&](bool ok, const char* msg) {
        if (!ok) {
            std::cout << "ECHEC : " << msg << "\n";
            echecs++;
        }
    };

    {
        Foule foule;
        foule.ajouter(std::make_unique<Ecolier>(5.0, 0.0));
        foule.ajouter(std::make_unique<PersonneAgee>(5.0, 0.0));
        foule.ajouter(std::make_unique<Vendeur>(6.0, 3.0));

        verifier(foule.nombre() == 3, "trois passants au depart");
        verifier(Passant::vivants() == 3, "trois objets en memoire");
        verifier(foule.collision(5, 0), "collision avec l'ecolier ou la personne agee");
        verifier(foule.collision(6, 3), "collision avec le vendeur");
        verifier(!foule.collision(5, 2), "pas de collision sur une voie libre");

        for (int i = 0; i < 200; i++) foule.avancer(0.1, 5);
        verifier(foule.nombre() == 1, "ecolier et personne agee ont fini de traverser");

        foule.avancer(0.1, 30);
        verifier(foule.nombre() == 0, "le vendeur est depasse et disparait");
        verifier(foule.nbCrees() == 3, "trois crees");
        verifier(foule.nbDetruits() == 3, "trois detruits");
        verifier(Passant::vivants() == 0, "plus aucun objet en memoire");

        foule.ajouter(std::make_unique<Ecolier>(40.0, 0.0));
    }
    verifier(Passant::vivants() == 0, "pas de fuite apres destruction de la foule");

    std::cout << (echecs == 0 ? "Tous les tests passent\n" : "Des tests ont echoue\n");
    return echecs == 0 ? 0 : 1;
}