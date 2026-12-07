#pragma once
#include <vector>
#include "Cellule.hpp"

class Grille {
public:
    Grille(int hauteur = 0, int largeur = 0);   // dimensions negatives : std::invalid_argument
    int hauteur() const;
    int largeur() const;
    Cellule& cellule(int l, int c);              // hors grille : std::out_of_range
    const Cellule& cellule(int l, int c) const;
    int compterVoisins(int l, int c) const;      // voisines vivantes (bords = morts)

    // deux grilles sont egales si elles ont les memes dimensions et les memes etats
    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const;

private:
    int hauteur_;
    int largeur_;
    std::vector<std::vector<Cellule>> cellules_;
};
