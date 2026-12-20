#pragma once
#include <array>

constexpr int NB_VOIES = 4;   
constexpr double DUREE_PARTIE = 90.0;   

enum class Case { Libre, NidDePoule, Boue, Ralentisseur, Etal };
using Rangee = std::array<Case, NB_VOIES>;

enum class Commande { Gauche, Droite, ToutDroit };