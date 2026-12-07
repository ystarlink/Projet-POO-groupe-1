#pragma once
#include <ostream>
#include <string>
#include "Grille.hpp"

// Format : "hauteur largeur" puis la grille en 0/1 séparés par des espaces.
// Toutes les erreurs (fichier absent, format invalide...) lèvent std::runtime_error.
class FichierGrille {
public:
    static Grille charger(const std::string& nomFichier);
    static void sauvegarder(const Grille& g, const std::string& nomFichier);
    static void ecrire(const Grille& g, std::ostream& flux);
};
