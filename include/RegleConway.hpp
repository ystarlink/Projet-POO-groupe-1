#pragma once
#include "Regle.hpp"

class RegleConway : public Regle {
    public:
        bool prochainEtat(const Grille& g, int l, int c) const override;
};
