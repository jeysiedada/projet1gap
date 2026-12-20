#include "Course.h"

Course::Course(unsigned graine, int livraisonsAFaire, bool avecPassants)
    : m_chaussee(graine), m_alea(graine + 12345u),
      m_livraisonsAFaire(livraisonsAFaire), m_avecPassants(avecPassants) {
    genererJusqua(10);
}

void Course::genererJusqua(int index) {
    while (static_cast<int>(m_rangees.size()) <= index) {
        m_rangees.push_back(m_chaussee.tirerRangee());
    }
}

void Course::avancer(double dt, Commande commande) {
    if (m_etat != EtatPartie::EnCours) return;

    m_temps += dt;
    m_accu += dt;
    m_foule.avancer(dt, m_rangeeMoto);

    while (m_accu >= SECONDES_PAR_RANGEE && m_etat == EtatPartie::EnCours) {
        m_accu -= SECONDES_PAR_RANGEE;
        pasDeMoto(commande);
    }

    if (m_etat == EtatPartie::EnCours && m_temps >= DUREE_PARTIE) {
        m_etat = EtatPartie::Defaite;   // temps ecoule, livraisons pas finies
    }
}

void Course::pasDeMoto(Commande commande) {
    if (commande == Commande::Gauche && m_voieMoto > 0) m_voieMoto--;
    if (commande == Commande::Droite && m_voieMoto < NB_VOIES - 1) m_voieMoto++;
    m_rangeeMoto++;
    genererJusqua(m_rangeeMoto + 10);

    if (m_avecPassants) faireApparaitrePassant();

    if (m_rangees[m_rangeeMoto][m_voieMoto] == Case::Libre) {
        m_score += 10;
    } else {
        m_abimees++;
    }
    if (m_foule.collision(m_rangeeMoto, m_voieMoto)) m_frolements++;

    if ((m_rangeeMoto + 1) % RANGEES_PAR_LIVRAISON == 0) {
        m_livraisons++;
        m_score += 100;
    }

    if (m_abimees >= MAX_ABIMEES || m_frolements >= MAX_FROLEMENTS) {
        m_etat = EtatPartie::Defaite;
    } else if (m_livraisons >= m_livraisonsAFaire) {
        m_etat = EtatPartie::Victoire;
    }
}

void Course::faireApparaitrePassant() {
    std::uniform_int_distribution<int> pourcent(0, 99);
    if (pourcent(m_alea) >= 25) return;

    std::uniform_int_distribution<int> sorte(0, 2);
    std::uniform_int_distribution<int> voie(0, NB_VOIES - 1);

    switch (sorte(m_alea)) {
    case 0:
        m_foule.ajouter(std::make_unique<Ecolier>(m_rangeeMoto + 2, 0.0));
        break;
    case 1:
        m_foule.ajouter(std::make_unique<PersonneAgee>(m_rangeeMoto + 6, 0.0));
        break;
    default:
        m_foule.ajouter(std::make_unique<Vendeur>(m_rangeeMoto + 5, voie(m_alea)));
        break;
    }
}