#include "VueConsole.hpp"
#include "FichierGrille.hpp"
#include <iostream>

void VueConsole::afficher(const Grille& g, int generation) {
    std::cout << "\n=== Generation " << generation << " ===\n";
    for (int l = 0; l < g.hauteur(); l++) {
        for (int c = 0; c < g.largeur(); c++)
            std::cout << g.cellule(l, c).symbole() << " ";
        std::cout << "\n";
    }
    // on garde la dernière génération dans un fichier
    FichierGrille::sauvegarder(g, "derniere_generation.txt");
}

bool VueConsole::estOuverte() const { return true; }
