#include "Grille.hpp"

Grille::Grille(int hauteur, int largeur)
    : hauteur_(hauteur), largeur_(largeur),
      cellules_(hauteur, std::vector<Cellule>(largeur)) {}

int Grille::hauteur() const { return hauteur_; }
int Grille::largeur() const { return largeur_; }

Cellule& Grille::cellule(int l, int c) { return cellules_[l][c]; }
const Cellule& Grille::cellule(int l, int c) const { return cellules_[l][c]; }

int Grille::compterVoisins(int l, int c) const {
    int total = 0;
    for (int i = l - 1; i <= l + 1; i++)
        for (int j = c - 1; j <= c + 1; j++) {
            if (i == l && j == c) continue;
            if (i < 0 || i >= hauteur_ || j < 0 || j >= largeur_) continue;
            if (cellules_[i][j].estVivante()) total++;
        }
    return total;
}
