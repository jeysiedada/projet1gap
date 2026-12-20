#include <iostream>
#include "../regles/Course.h"

// Pilote automatique : regarde 8 rangees devant et choisit une voie qui ne
// mene pas dans une impasse.
Commande pilote(const Course& c) {
    const int H = 8;
    int r0 = c.rangeeMoto() + 1;

    std::array<bool, NB_VOIES> bon{};
    for (int v = 0; v < NB_VOIES; v++) bon[v] = (c.rangee(r0 + H)[v] == Case::Libre);

    for (int k = H - 1; k >= 0; k--) {
        std::array<bool, NB_VOIES> nv{};
        for (int v = 0; v < NB_VOIES; v++) {
            if (c.rangee(r0 + k)[v] != Case::Libre) continue;
            for (int u = v - 1; u <= v + 1; u++) {
                if (u >= 0 && u < NB_VOIES && bon[u]) nv[v] = true;
            }
        }
        bon = nv;
    }

    int v = c.voieMoto();
    if (bon[v]) return Commande::ToutDroit;
    if (v > 0 && bon[v - 1]) return Commande::Gauche;
    if (v < NB_VOIES - 1 && bon[v + 1]) return Commande::Droite;
    return Commande::ToutDroit;
}

int main() {
    int echecs = 0;
    auto verifier = [&](bool ok, const char* msg) {
        if (!ok) {
            std::cout << "ECHEC : " << msg << "\n";
            echecs++;
        }
    };

    {
        // Scenario 1 : victoire (2 livraisons, sans passants, pilote automatique)
        Course c(7, 2, false);
        for (int i = 0; i < 2000 && c.etat() == EtatPartie::EnCours; i++) {
            c.avancer(0.05, pilote(c));
        }
        verifier(c.etat() == EtatPartie::Victoire, "scenario 1 : victoire attendue");
        verifier(c.livraisons() == 2, "scenario 1 : 2 livraisons");
        verifier(c.abimees() == 0, "scenario 1 : aucune commande abimee");
        verifier(c.score() > 0, "scenario 1 : score positif");
        verifier(c.temps() < DUREE_PARTIE, "scenario 1 : fini avant 90 s");
    }
    {
        // Scenario 2 : defaite par obstacles (la moto va toujours tout droit)
        Course c(3, 1000, false);
        for (int i = 0; i < 2000 && c.etat() == EtatPartie::EnCours; i++) {
            c.avancer(0.05, Commande::ToutDroit);
        }
        verifier(c.etat() == EtatPartie::Defaite, "scenario 2 : defaite attendue");
        verifier(c.abimees() >= MAX_ABIMEES || c.temps() >= DUREE_PARTIE,
                 "scenario 2 : defaite par commandes abimees ou par le temps");
    }
    {
        // Scenario 3 : la partie dure exactement 90 secondes
        Course c(11, 1000, false);
        for (int i = 0; i < 4000 && c.etat() == EtatPartie::EnCours; i++) {
            c.avancer(0.05, pilote(c));
        }
        verifier(c.etat() == EtatPartie::Defaite, "scenario 3 : defaite au temps");
        verifier(c.temps() >= DUREE_PARTIE && c.temps() < DUREE_PARTIE + 0.1,
                 "scenario 3 : arret a 90 secondes");
    }
    {
        // Scenario 4 : toujours une fin, et aucun passant ne reste en memoire
        for (unsigned g = 1; g <= 200; g++) {
            Course c(g, 3, true);
            for (int i = 0; i < 4000 && c.etat() == EtatPartie::EnCours; i++) {
                c.avancer(0.05, pilote(c));
            }
            verifier(c.etat() != EtatPartie::EnCours, "scenario 4 : la partie se termine");
            verifier(c.temps() < DUREE_PARTIE + 0.1, "scenario 4 : jamais plus de 90 s");
        }
    }
    verifier(Passant::vivants() == 0, "aucun passant en memoire apres les parties");

    std::cout << (echecs == 0 ? "Tous les tests passent\n" : "Des tests ont echoue\n");
    return echecs == 0 ? 0 : 1;
}