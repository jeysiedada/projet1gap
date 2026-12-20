// regles/Route.hpp
#pragma once
#include <memory>
#include <vector>

enum class EtatCourse { EnCours, Victoire, Defaite };
enum class TypeTroncon { Saine, Defoncee, Bonus };

struct Troncon {
    int id;
    TypeTroncon type;
    bool franchi = false;
    virtual ~Troncon() = default;
};

struct RouteSaine : Troncon { RouteSaine(int i) { id = i; type = TypeTroncon::Saine; } };
struct NidDePoule : Troncon { NidDePoule(int i) { id = i; type = TypeTroncon::Defoncee; } };
struct BonusRoute : Troncon { BonusRoute(int i) { id = i; type = TypeTroncon::Bonus; } };

class Course {
public:
    int score = 0;
    int integriteMoto = 100;
    EtatCourse etat = EtatCourse::EnCours;
    std::vector<std::unique_ptr<Troncon>> troncons;

    void tirerTroncon(TypeTroncon t);
    void avancer();
};