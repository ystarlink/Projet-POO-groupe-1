#pragma once
#include "Etat.hpp"

class EtatVivant : public Etat {
public:
    bool estVivant() const override;
    char symbole() const override;
};
