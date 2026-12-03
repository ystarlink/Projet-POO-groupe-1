#pragma once
#include <vector>
#include "Cellule.hpp"

class Grille {
public:
    Grille(int hauteur = 0, int largeur = 0);
    int hauteur() const;
    int largeur() const;
    Cellule& cellule(int l, int c);
    const Cellule& cellule(int l, int c) const;
    int compterVoisins(int l, int c) const;   // voisines vivantes (bords = morts)

private:
    int hauteur_;
    int largeur_;
    std::vector<std::vector<Cellule>> cellules_;
};
