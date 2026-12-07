#include "../include/RegleConway.hpp"

bool RegleConway::prochainEtat(const Grille& g, int l, int c) const {
    int n = g.compterVoisins(l, c);
    if (g.cellule(l, c).estVivante())
        return n == 2 || n == 3;     // survie
    return n == 3;                   // naissance
}
