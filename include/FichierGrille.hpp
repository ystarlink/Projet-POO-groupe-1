#pragma once
#include <string>
#include "Grille.hpp"

// Format : "hauteur largeur" puis la grille en 0/1 séparés par des espaces
class FichierGrille {
public:
    static Grille charger(const std::string& nomFichier);
    static void sauvegarder(const Grille& g, const std::string& nomFichier);
};
