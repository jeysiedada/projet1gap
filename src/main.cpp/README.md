
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <limits>

using namespace std;

// Configuration du jeu
const int NOMBRE_VOIES = 3;
const int MAX_COMMANDES_ABIMEES = 3;

// Informations du joueur
struct Joueur {
    int voie;
    int commandesReussies;
    int commandesAbimees;
    int score;
};

// Obstacles possibles
string obstacles[] = {
    "Nid-de-poule",
    "Boue",
    "Ralentisseur",
    "Etal du marche"
};

// Affichage du titre
void afficherTitre() {
    cout << "\n====================================\n";
    cout << "  LE LIVREUR DES ROUTES DEFONCEES\n";
    cout << "====================================\n";
}

// Affichage des statistiques
void afficherStatistiques(const Joueur& joueur) {
    cout << "\n---------- STATISTIQUES ----------\n";
    cout << "Score : " << joueur.score << endl;
    cout << "Livraisons reussies : "
         << joueur.commandesReussies << endl;
    cout << "Commandes abimees : "
         << joueur.commandesAbimees << "/"
         << MAX_COMMANDES_ABIMEES << endl;
    cout << "----------------------------------\n";
}

// Affichage de la route
void afficherRoute(int voieObstacle, const string& obstacle,
                   int voieJoueur) {
    cout << "\n========== ROUTE ==========\n";

    for (int i = 0; i < NOMBRE_VOIES; i++) {
        cout << "| ";

        if (i == voieJoueur) {
            cout << "LIVREUR";
        } else if (i == voieObstacle) {
            cout << obstacle;
        } else {
            cout << "LIBRE";
        }

        cout << " | ";
    }

    cout << "\n===========================\n";
}

// Déplacement du joueur
void deplacerJoueur(Joueur& joueur, char direction) {
    if (direction == 'a' || direction == 'A') {
        if (joueur.voie > 0) {
            joueur.voie--;
        } else {
            cout << "Vous etes deja sur la voie gauche.\n";
        }
    }
    else if (direction == 'd' || direction == 'D') {
        if (joueur.voie < NOMBRE_VOIES - 1) {
            joueur.voie++;
        } else {
            cout << "Vous etes deja sur la voie droite.\n";
        }
    }
}

// Vérification des collisions
void verifierCollision(Joueur& joueur, int voieObstacle) {
    if (joueur.voie == voieObstacle) {
        cout << "\nATTENTION ! Collision avec un obstacle !\n";

        joueur.commandesAbimees++;

        cout << "Une commande a ete endommagee.\n";
    } else {
        cout << "\nBravo ! Obstacle evite.\n";

        joueur.score += 10;
    }
}

// Fonction principale du jeu
void jouer() {
    Joueur joueur = {1, 0, 0, 0};

    int numeroTour = 0;
    bool partieEnCours = true;

    while (partieEnCours) {

        numeroTour++;

        cout << "\n\n========== TOUR "
             << numeroTour << " ==========\n";

        afficherStatistiques(joueur);

        // Génération aléatoire d'un obstacle
        int voieObstacle = rand() % NOMBRE_VOIES;

        int typeObstacle =
            rand() % (sizeof(obstacles) / sizeof(obstacles[0]));

        string obstacle = obstacles[typeObstacle];

        cout << "\nObstacle detecte : " << obstacle << endl;

        afficherRoute(voieObstacle, obstacle, joueur.voie);

        // Commandes du joueur
        cout << "\nDeplacement :\n";
        cout << "A : Aller a gauche\n";
        cout << "D : Aller a droite\n";
        cout << "S : Continuer tout droit\n";
        cout << "Q : Quitter la partie\n";

        cout << "\nVotre choix : ";

        char choix;
        cin >> choix;

        if (choix == 'q' || choix == 'Q') {
            cout << "\nVous avez quitte la partie.\n";
            break;
        }

        if (choix != 'a' && choix != 'A' &&
            choix != 'd' && choix != 'D' &&
            choix != 's' && choix != 'S') {

            cout << "Commande invalide. Reessayez.\n";
            numeroTour--;
            continue;
        }

        // Déplacement
        deplacerJoueur(joueur, choix);

        // Vérification des collisions
        verifierCollision(joueur, voieObstacle);

        // Livraison tous les 5 tours
        if (numeroTour % 5 == 0) {
            joueur.commandesReussies++;

            cout << "\nFELICITATIONS ! Livraison reussie !\n";
        }

        // Vérification de la défaite
        if (joueur.commandesAbimees >= MAX_COMMANDES_ABIMEES) {
            cout << "\nGAME OVER !\n";
            cout << "Vous avez abime trois commandes.\n";

            partieEnCours = false;
        }
    }

    // Résultat final
    cout << "\n========== FIN DE PARTIE ==========\n";

    afficherStatistiques(joueur);

    cout << "Merci d'avoir joue !\n";
}

// Programme principal
int main() {
    srand(time(0));

    int choix;

    afficherTitre();

    cout << "\n1. Nouvelle partie\n";
    cout << "2. Quitter\n";

    cout << "\nVotre choix : ";
    cin >> choix;

    if (choix == 1) {
        jouer();
    }
    else {
        cout << "\nA bientot !\n";
    }

    return 0;
}
