#pragma once
#include <string>

struct Donnees {
    int meilleurScore = 0;
    int partiesJouees = 0;
};

bool Enregistrer(const std::string& chemin, const Donnees& d);
Donnees Charger(const std::string& chemin);
#pragma once
#include <string>

struct Donnees {
    int meilleurScore = 0;
    int volume = 80;          // 0 a 100
    bool sonActif = true;
};

// Fichier absent ou ligne illisible : la valeur par defaut est gardee.
Donnees charger(const std::string& chemin);
// Retourne false si l'ecriture echoue.
bool enregistrer(const std::string& chemin, const Donnees& d);