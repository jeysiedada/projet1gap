#include "Chaussee.h"

Chaussee::Chaussee(unsigned graine) : m_alea(graine), m_couloir(1) {}

Rangee Chaussee::tirerRangee() {
    std::uniform_int_distribution<int> pas(-1, 1);
    int nouveau = m_couloir + pas(m_alea);
    if (nouveau < 0) nouveau = 0;
    if (nouveau > NB_VOIES - 1) nouveau = NB_VOIES - 1;
    m_couloir = nouveau;

    std::uniform_int_distribution<int> pourcent(0, 99);
    std::uniform_int_distribution<int> typeObstacle(1, 4);

    Rangee r;
    for (int v = 0; v < NB_VOIES; v++) {
        if (v == m_couloir || pourcent(m_alea) >= 40) {
            r[v] = Case::Libre;
        } else {
            r[v] = static_cast<Case>(typeObstacle(m_alea));
        }
    }
    return r;
}