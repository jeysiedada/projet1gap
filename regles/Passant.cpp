#include "Passant.h"
#include <algorithm>
#include <cmath>
#include <iterator>

static int s_vivants = 0;

Passant::Passant(double rangee, double voie) : m_rangee(rangee), m_voie(voie) {
    s_vivants++;
}

Passant::~Passant() {
    s_vivants--;
}

int Passant::vivants() {
    return s_vivants;
}

bool Passant::occupe(int rangee, int voie) const {
    return static_cast<int>(m_rangee) == rangee
        && static_cast<int>(std::lround(m_voie)) == voie;
}

void Ecolier::avancer(double dt) {
    m_voie += 3.0 * dt;
    if (m_voie > NB_VOIES - 0.5) m_termine = true;
}

void PersonneAgee::avancer(double dt) {
    m_voie += 0.8 * dt;
    if (m_voie > NB_VOIES - 0.5) m_termine = true;
}

void Vendeur::avancer(double dt) {
    m_rangee += 0.5 * dt;
}

void Foule::ajouter(std::unique_ptr<Passant> p) {
    m_passants.push_back(std::move(p));
    m_crees++;
}

void Foule::avancer(double dt, int rangeeMoto) {
    for (auto& p : m_passants) p->avancer(dt);

    auto it = std::remove_if(m_passants.begin(), m_passants.end(),
        [&](const std::unique_ptr<Passant>& p) {
            return p->termine() || p->rangee() < rangeeMoto - 2;
        });
    m_detruits += static_cast<int>(std::distance(it, m_passants.end()));
    m_passants.erase(it, m_passants.end());
}

bool Foule::collision(int rangee, int voie) const {
    for (const auto& p : m_passants) {
        if (p->occupe(rangee, voie)) return true;
    }
    return false;
}