#pragma once
#include "Grille.hpp"

class Regle {                        // classe abstraite
    public:
        virtual ~Regle() {}
        // true si la cellule (l, c) sera vivante à la génération suivante
        virtual bool prochainEtat(const Grille& g, int l, int c) const = 0;
};
