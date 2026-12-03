#include "FichierGrille.hpp"
#include <fstream>

Grille FichierGrille::charger(const std::string& nomFichier) {
    std::ifstream f(nomFichier);
    int h = 0, w = 0;
    f >> h >> w;                     // si le fichier est absent : grille vide 0x0
    Grille g(h, w);
    for (int l = 0; l < h; l++)
        for (int c = 0; c < w; c++) {
            int v = 0;
            f >> v;
            g.cellule(l, c).setVivante(v == 1);
        }
    return g;
}

void FichierGrille::sauvegarder(const Grille& g, const std::string& nomFichier) {
    std::ofstream f(nomFichier);
    f << g.hauteur() << " " << g.largeur() << "\n";
    for (int l = 0; l < g.hauteur(); l++) {
        for (int c = 0; c < g.largeur(); c++)
            f << (g.cellule(l, c).estVivante() ? 1 : 0) << " ";
        f << "\n";
    }
}
