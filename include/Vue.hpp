#pragma once
#include "Grille.hpp"

class Vue {                          // interface
    public:
        virtual ~Vue() {}
        virtual void afficher(const Grille& g, int generation) = 0;
        virtual bool estOuverte() const = 0;
};
