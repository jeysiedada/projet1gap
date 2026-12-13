#include <iostream>
#include <string>
#include <vector>

int main() {
    
    std::vector<std::string> route = {
        "....", ".O..", "..~.", "E...", "...=",
        ".O..", "....", "~...", "..E.", "...."
    };
    int voie = 1;       
    int ligne = 0;      

    while (ligne < (int)route.size()) {
        for (int k = 4; k >= 0; k--) {
            int i = ligne + k;
            std::string affichage = "....";          
            if (i < (int)route.size()) affichage = route[i];
            if (k == 0) affichage[voie] = 'M';      
            std::cout << " | ";
            for (char c : affichage) std::cout << c << ' ';
            std::cout << "|\n";
        }

        std::cout << "Choix (g = gauche, d = droite, Entree = tout droit) : ";
        std::string choix;
        std::getline(std::cin, choix);

        if (choix == "g" && voie > 0) voie--;
        if (choix == "d" && voie < 3) voie++;
        ligne++;
    }
    std::cout << "Fin de la route !\n";
    return 0;
}