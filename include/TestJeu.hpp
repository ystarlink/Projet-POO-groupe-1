#pragma once
#include <ostream>
#include <string>
#include <vector>
#include "Grille.hpp"
#include "Regle.hpp"

// Tests unitaires du jeu de la vie.
class TestJeu {
public:
    // Grille obtenue après `iterations` générations (iterations >= 0).
    static Grille simuler(const Grille& initiale, int iterations, Regle& regle);

    // Vrai si la grille obtenue après `iterations` générations égale la grille attendue.
    static bool verifier(const Grille& initiale, const Grille& attendue, int iterations, Regle& regle);

    // Même test à partir de deux fichiers ; affiche les grilles en cas d'échec.
    static bool verifierFichiers(const std::string& fichierInitial, const std::string& fichierAttendu,
                                 int iterations, Regle& regle, std::ostream& sortie);

    // Lance tous les cas intégrés ; renvoie le nombre d'échecs.
    static int executerTous(std::ostream& sortie);

    // Construit une grille à partir de lignes de '0' et '1' (ex : "0110").
    static Grille depuisTexte(const std::vector<std::string>& lignes);
};
