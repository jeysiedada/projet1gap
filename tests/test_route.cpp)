// tests/test_route.cpp
#include "../regles/Route.hpp"
#include <cassert>
#include <iostream>

int main() {
    Course c;
    c.tirerTroncon(TypeTroncon::Bonus);
    c.tirerTroncon(TypeTroncon::Defoncee);
    c.tirerTroncon(TypeTroncon::Bonus);
    c.avancer();
    assert(c.score == 200 && c.etat == EtatCourse::Victoire);

    Course ko;
    ko.tirerTroncon(TypeTroncon::Defoncee);
    ko.tirerTroncon(TypeTroncon::Defoncee);
    ko.tirerTroncon(TypeTroncon::Defoncee);
    ko.avancer();
    assert(ko.etat == EtatCourse::Defaite);

    std::cout << "OK S3 AN1-35\n";
    return 0;
}