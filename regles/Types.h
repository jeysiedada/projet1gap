#pragma once
#include <array>

constexpr int NB_VOIES = 4;

enum class Case { Libre, NidDePoule, Boue, Ralentisseur, Etal };
using Rangee = std::array<Case, NB_VOIES>;

enum class Commande { Gauche, Droite, ToutDroit };