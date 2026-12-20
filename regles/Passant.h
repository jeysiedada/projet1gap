#pragma once
#include <memory>
#include <vector>
#include "Types.h"

class Passant {
public:
    Passant(double rangee, double voie);
    virtual ~Passant();
    Passant(const Passant&) = delete;
    Passant& operator=(const Passant&) = delete;

    virtual void avancer(double dt) = 0;
    virtual const char* nom() const = 0;

    bool occupe(int rangee, int voie) const;
    bool termine() const { return m_termine; }
    double rangee() const { return m_rangee; }
    double voie() const { return m_voie; }
    static int vivants();

protected:
    double m_rangee;
    double m_voie;
    bool m_termine = false;
};

class Ecolier : public Passant {
public:
    Ecolier(double rangee, double voie) : Passant(rangee, voie) {}
    void avancer(double dt) override;
    const char* nom() const override { return "Ecolier"; }
};

class PersonneAgee : public Passant {
public:
    PersonneAgee(double rangee, double voie) : Passant(rangee, voie) {}
    void avancer(double dt) override;
    const char* nom() const override { return "Personne agee"; }
};

class Vendeur : public Passant {
public:
    Vendeur(double rangee, double voie) : Passant(rangee, voie) {}
    void avancer(double dt) override;
    const char* nom() const override { return "Vendeur"; }
};

class Foule {
public:
    void ajouter(std::unique_ptr<Passant> p);
    void avancer(double dt, int rangeeMoto);
    bool collision(int rangee, int voie) const;
    int nombre() const { return static_cast<int>(m_passants.size()); }
    int nbCrees() const { return m_crees; }
    int nbDetruits() const { return m_detruits; }

private:
    std::vector<std::unique_ptr<Passant>> m_passants;
    int m_crees = 0;
    int m_detruits = 0;
};