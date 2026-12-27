#pragma once
#include <random>
#include "Types.h"

class Chaussee {
public:
    explicit Chaussee(unsigned graine);
    Rangee tirerRangee();

private:
    std::mt19937 m_alea;
    int m_couloir;
};