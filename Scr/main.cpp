
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

// Configuration du jeu
const int NOMBRE_VOIES = 4;
const int MAX_COMMANDES_ABIMEES = 3;

// Informations du joueur
struct Joueur {
    int ligne;
    int voie;
    int commandesReussies;
    int commandesAbimees;
    int score;
};

// Informations d'un obstacle
struct Obstacle {
    int ligne;
    int voie;
    std::string nom;
};

// Liste des obstacles possibles
std::string obstacles[] = {
    "Nid-de-poule",
    "Boue",
    "Ralentisseur",
    "Etal du marche"
};

// Affichage du titre
void afficherTitre() {
    std::cout << "\n====================================\n";
    std::cout << "   LE LIVREUR DES ROUTES DEFONCEES\n";
    std::cout << "====================================\n";
}

// Affichage des statistiques
void afficherStatistiques(const Joueur& joueur) {
    std::cout << "\n---------- STATISTIQUES ----------\n";
    std::cout << "Ligne : " << joueur.ligne << "\n";
    std::cout << "Voie : " << joueur.voie << "\n";
    std::cout << "Score : " << joueur.score << "\n";
    std::cout << "Livraisons reussies : "
              << joueur.commandesReussies << "\n";
    std::cout << "Commandes abimees : "
              << joueur.commandesAbimees << "/"
              << MAX_COMMANDES_ABIMEES << "\n";
    std::cout << "----------------------------------\n";
}

// Affichage de la route
void afficherRoute(const Joueur& joueur,
                   const Obstacle& obstacle) {

    std::cout << "\n========== ROUTE ==========\n";

    // Affichage de la position actuelle de la moto
    std::cout << "Ligne " << joueur.ligne << " : ";

    for (int i = 1; i <= NOMBRE_VOIES; i++) {

        if (i == joueur.voie) {
            std::cout << "| MOTO |";
        } else {
            std::cout << "| LIBRE |";
        }
    }

    std::cout << "\n";

    // Affichage de la prochaine ligne
    std::cout << "Ligne " << obstacle.ligne << " : ";

    for (int i = 1; i <= NOMBRE_VOIES; i++) {

        if (i == obstacle.voie) {
            std::cout << "| OBSTACLE |";
        } else {
            std::cout << "| LIBRE |";
        }
    }

    std::cout << "\n";
    std::cout << "Obstacle : " << obstacle.nom << "\n";
    std::cout << "===========================\n";
}

// Deplacement du joueur
void deplacerJoueur(Joueur& joueur, char direction) {

    if (direction == 'a' || direction == 'A') {

        if (joueur.voie > 1) {
            joueur.voie--;
        } else {
            std::cout << "Vous etes deja sur la voie gauche.\n";
        }

    } else if (direction == 'd' || direction == 'D') {

        if (joueur.voie < NOMBRE_VOIES) {
            joueur.voie++;
        } else {
            std::cout << "Vous etes deja sur la voie droite.\n";
        }
    }

    // Avancement sur la ligne suivante
    joueur.ligne++;
}

// Verification des collisions
void verifierCollision(Joueur& joueur,
                       const Obstacle& obstacle) {

    if (joueur.ligne == obstacle.ligne &&
        joueur.voie == obstacle.voie) {

        std::cout << "\nATTENTION ! Collision avec un obstacle !\n";

        joueur.commandesAbimees++;

        std::cout << "Une commande a ete endommagee.\n";

    } else {

        std::cout << "\nBravo ! Obstacle evite.\n";

        joueur.score += 10;
    }
}

// Fonction principale du jeu
void jouer() {

    Joueur joueur = {0, 2, 0, 0, 0};

    int numeroTour = 0;
    bool partieEnCours = true;

    while (partieEnCours) {

        numeroTour++;

        std::cout << "\n\n========== TOUR "
                  << numeroTour << " ==========\n";

        afficherStatistiques(joueur);

        // Generation aleatoire d'un obstacle
        Obstacle obstacle;

        obstacle.ligne = joueur.ligne + 1;

        int nombreObstacles =
            sizeof(obstacles) / sizeof(obstacles[0]);

        obstacle.voie = rand() % NOMBRE_VOIES + 1;

        int typeObstacle = rand() % nombreObstacles;

        obstacle.nom = obstacles[typeObstacle];

        // Affichage de la route
        afficherRoute(joueur, obstacle);

        // Commandes du joueur
        std::cout << "\nDeplacement :\n";
        std::cout << "A : Aller a gauche\n";
        std::cout << "D : Aller a droite\n";
        std::cout << "S : Continuer tout droit\n";
        std::cout << "Q : Quitter la partie\n";

        std::cout << "\nVotre choix : ";

        char choix;
        std::cin >> choix;

        if (choix == 'q' || choix == 'Q') {

            std::cout << "\nVous avez quitte la partie.\n";
            break;
        }

        if (choix != 'a' && choix != 'A' &&
            choix != 'd' && choix != 'D' &&
            choix != 's' && choix != 'S') {

            std::cout << "Commande invalide. Reessayez.\n";

            numeroTour--;
            continue;
        }

        // Deplacement de la moto
        deplacerJoueur(joueur, choix);

        // Verification des collisions
        verifierCollision(joueur, obstacle);

        // Livraison tous les 5 tours
        if (numeroTour % 5 == 0) {

            joueur.commandesReussies++;

            std::cout << "\nFELICITATIONS ! Livraison reussie !\n";
        }

        // Verification de la defaite
        if (joueur.commandesAbimees >=
            MAX_COMMANDES_ABIMEES) {

            std::cout << "\nGAME OVER !\n";
            std::cout << "Vous avez abime trois commandes.\n";

            partieEnCours = false;
        }
    }

    // Resultat final
    std::cout << "\n========== FIN DE PARTIE ==========\n";

    afficherStatistiques(joueur);

    std::cout << "Merci d'avoir joue !\n";
}

// Programme principal
int main() {

    srand(time(0));

    int choix;

    afficherTitre();

    std::cout << "\n1. Nouvelle partie\n";
    std::cout << "2. Quitter\n";

    std::cout << "\nVotre choix : ";
    std::cin >> choix;

    if (choix == 1) {

        jouer();

    } else {

        std::cout << "\nA bientot !\n";
    }

    return 0;
}
