#pragma once
#include <random>
#include <vector>
#include "Types.h"
#include "Chaussee.h"
#include "Passant.h"

enum class EtatPartie { EnCours, Victoire, Defaite };

constexpr int MAX_ABIMEES = 3;            // commandes abimees avant la defaite
constexpr int MAX_FROLEMENTS = 3;         // passants frolees avant la defaite
constexpr int RANGEES_PAR_LIVRAISON = 20; // une livraison toutes les 20 rangees
constexpr double SECONDES_PAR_RANGEE = 0.5;

class Course {
public:
    Course(unsigned graine, int livraisonsAFaire, bool avecPassants = true);

    // dt = temps ecoule depuis le dernier appel (en secondes)
    void avancer(double dt, Commande commande);

    EtatPartie etat() const { return m_etat; }
    int score() const { return m_score; }
    double temps() const { return m_temps; }
    int voieMoto() const { return m_voieMoto; }
    int rangeeMoto() const { return m_rangeeMoto; }
    int livraisons() const { return m_livraisons; }
    int livraisonsAFaire() const { return m_livraisonsAFaire; }
    int abimees() const { return m_abimees; }
    int frolements() const { return m_frolements; }
    const Rangee& rangee(int index) const { return m_rangees[index]; }
    const Foule& foule() const { return m_foule; }

private:
    void genererJusqua(int index);
    void pasDeMoto(Commande commande);
    void faireApparaitrePassant();

    Chaussee m_chaussee;
    std::mt19937 m_alea;
    std::vector<Rangee> m_rangees;
    Foule m_foule;
    int m_livraisonsAFaire;
    bool m_avecPassants;

    EtatPartie m_etat = EtatPartie::EnCours;
    int m_score = 0;
    double m_temps = 0.0;
    double m_accu = 0.0;
    int m_voieMoto = 1;
    int m_rangeeMoto = -1;   // la moto part juste avant la rangee 0
    int m_livraisons = 0;
    int m_abimees = 0;
    int m_frolements = 0;
};