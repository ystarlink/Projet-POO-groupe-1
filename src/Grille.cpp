#include "../include/Grille.hpp"
#include <cstddef>
#include <stdexcept>

namespace {
std::size_t dimension(int n) {
    if (n < 0) throw std::invalid_argument("Grille : dimension negative");
    return static_cast<std::size_t>(n);
}
}  // namespace

Grille::Grille(int hauteur, int largeur)
    : hauteur_(hauteur), largeur_(largeur),
      cellules_(dimension(hauteur), std::vector<Cellule>(dimension(largeur))) {}

int Grille::hauteur() const { return hauteur_; }
int Grille::largeur() const { return largeur_; }

// at() leve std::out_of_range si les indices sont hors de la grille
Cellule& Grille::cellule(int l, int c) {
    return cellules_.at(static_cast<std::size_t>(l)).at(static_cast<std::size_t>(c));
}
const Cellule& Grille::cellule(int l, int c) const {
    return cellules_.at(static_cast<std::size_t>(l)).at(static_cast<std::size_t>(c));
}

int Grille::compterVoisins(int l, int c) const {
    int total = 0;
    for (int i = l - 1; i <= l + 1; i++)
        for (int j = c - 1; j <= c + 1; j++) {
            if (i == l && j == c) continue;
            if (i < 0 || i >= hauteur_ || j < 0 || j >= largeur_) continue;
            if (cellule(i, j).estVivante()) total++;
        }
    return total;
}

bool Grille::operator==(const Grille& autre) const {
    if (hauteur_ != autre.hauteur_ || largeur_ != autre.largeur_) return false;
    for (int l = 0; l < hauteur_; l++)
        for (int c = 0; c < largeur_; c++)
            if (cellule(l, c).estVivante() != autre.cellule(l, c).estVivante()) return false;
    return true;
}

bool Grille::operator!=(const Grille& autre) const { return !(*this == autre); }
