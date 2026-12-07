#include "../include/FichierGrille.hpp"
#include <fstream>
#include <stdexcept>

namespace {
const int TAILLE_MAX = 2000;   // dimension maximale acceptée (évite une allocation démesurée)
}

Grille FichierGrille::charger(const std::string& nomFichier) {
    std::ifstream f(nomFichier);
    if (!f) throw std::runtime_error("Impossible d'ouvrir le fichier : " + nomFichier);

    int h = 0, w = 0;
    if (!(f >> h >> w))
        throw std::runtime_error("Premiere ligne invalide (attendu : hauteur largeur)");
    if (h <= 0 || w <= 0 || h > TAILLE_MAX || w > TAILLE_MAX)
        throw std::runtime_error("Dimensions invalides : " + std::to_string(h) + " x " +
                                 std::to_string(w) + " (entre 1 et " +
                                 std::to_string(TAILLE_MAX) + " attendu)");

    Grille g(h, w);
    for (int l = 0; l < h; l++)
        for (int c = 0; c < w; c++) {
            const std::string position =
                " (ligne " + std::to_string(l + 1) + ", colonne " + std::to_string(c + 1) + ")";
            int v = 0;
            if (!(f >> v))
                throw std::runtime_error("Fichier incomplet ou valeur non numerique" + position);
            if (v != 0 && v != 1)
                throw std::runtime_error("Valeur " + std::to_string(v) +
                                         " invalide, seuls 0 et 1 sont acceptes" + position);
            g.cellule(l, c).setVivante(v == 1);
        }

    std::string reste;
    if (f >> reste)
        throw std::runtime_error("Donnees en trop apres la grille : '" + reste + "'");
    return g;
}

void FichierGrille::ecrire(const Grille& g, std::ostream& flux) {
    flux << g.hauteur() << " " << g.largeur() << "\n";
    for (int l = 0; l < g.hauteur(); l++) {
        for (int c = 0; c < g.largeur(); c++) {
            if (c > 0) flux << " ";
            flux << (g.cellule(l, c).estVivante() ? 1 : 0);
        }
        flux << "\n";
    }
}

void FichierGrille::sauvegarder(const Grille& g, const std::string& nomFichier) {
    std::ofstream f(nomFichier);
    if (!f) throw std::runtime_error("Impossible d'ecrire dans le fichier : " + nomFichier);
    ecrire(g, f);
    f.flush();
    if (!f) throw std::runtime_error("Erreur d'ecriture dans le fichier : " + nomFichier);
}
