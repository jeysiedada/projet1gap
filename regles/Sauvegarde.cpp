#include "Sauvegarde.h"
#include <fstream>

bool Enregistrer(const std::string& chemin, const Donnees& d) {
    std::ofstream f(chemin);
    f << "meilleurScore " << d.meilleurScore << "\n";
    f << "partiesJouees " << d.partiesJouees << "\n";
    f.flush();
    return f.good();
}

Donnees Charger(const std::string& chemin) {
    Donnees d;
    std::ifstream f(chemin);
    std::string cle;
    int valeur;
    while (f >> cle >> valeur) {
        if (cle == "meilleurScore") d.meilleurScore = valeur;
        if (cle == "partiesJouees") d.partiesJouees = valeur;
    }
    return d;
}