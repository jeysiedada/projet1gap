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
#include "Sauvegarde.h"
#include <filesystem>
#include <fstream>
#include <sstream>

Donnees charger(const std::string& chemin) {
    Donnees d;
    std::ifstream f(chemin);
    std::string ligne;
    while (std::getline(f, ligne)) {
        const auto egal = ligne.find('=');
        if (egal == std::string::npos) continue;
        const std::string cle = ligne.substr(0, egal);
        std::istringstream flux(ligne.substr(egal + 1));
        int v = 0;
        if (!(flux >> v) || v < 0) continue;
        if (cle == "meilleurScore") d.meilleurScore = v;
        else if (cle == "volume" && v <= 100) d.volume = v;
        else if (cle == "son") d.sonActif = (v != 0);
    }
    return d;
}

bool enregistrer(const std::string& chemin, const Donnees& d) {
    // On ecrit a cote puis on remplace : un plantage ne vide pas la sauvegarde.
    const std::string temp = chemin + ".tmp";
    {
        std::ofstream f(temp);
        f << "meilleurScore=" << d.meilleurScore << '\n'
          << "volume=" << d.volume << '\n'
          << "son=" << (d.sonActif ? 1 : 0) << '\n';
        f.close();
        if (!f) return false;
    }
    std::error_code erreur;
    std::filesystem::rename(temp, chemin, erreur);
    if (erreur) {             // certains MinGW refusent de remplacer
        std::filesystem::remove(chemin, erreur);
        std::filesystem::rename(temp, chemin, erreur);
    }
    return !erreur;
}
