#pragma once
#include "Etat.hpp"

class EtatMort : public Etat {
public:
    bool estVivant() const override;
    char symbole() const override;
};
