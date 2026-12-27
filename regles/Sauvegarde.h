#pragma once
#include <string>

struct Donnees {
    int meilleurScore = 0;
    int partiesJouees = 0;
};

bool Enregistrer(const std::string& chemin, const Donnees& d);
Donnees Charger(const std::string& chemin);