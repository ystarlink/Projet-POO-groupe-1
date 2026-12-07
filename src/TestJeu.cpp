#include "../include/TestJeu.hpp"
#include <cstddef>
#include <stdexcept>
#include "../include/FichierGrille.hpp"
#include "../include/Jeu.hpp"
#include "../include/RegleConway.hpp"
#include "../include/VueMuette.hpp"

namespace {

void afficherGrille(std::ostream& sortie, const Grille& g) {
    for (int l = 0; l < g.hauteur(); l++) {
        sortie << "    ";
        for (int c = 0; c < g.largeur(); c++) sortie << g.cellule(l, c).symbole() << " ";
        sortie << "\n";
    }
}

struct Cas {
    std::string nom;
    std::vector<std::string> initiale;
    std::vector<std::string> attendue;
    int iterations;
    bool succesAttendu;   // false : on vérifie que le test détecte bien une différence
};

}  // namespace

Grille TestJeu::depuisTexte(const std::vector<std::string>& lignes) {
    if (lignes.empty() || lignes[0].empty())
        throw std::invalid_argument("depuisTexte : grille vide");
    const std::size_t largeur = lignes[0].size();
    Grille g(static_cast<int>(lignes.size()), static_cast<int>(largeur));
    for (std::size_t l = 0; l < lignes.size(); l++) {
        if (lignes[l].size() != largeur)
            throw std::invalid_argument("depuisTexte : lignes de longueurs differentes");
        for (std::size_t c = 0; c < largeur; c++) {
            const char car = lignes[l][c];
            if (car != '0' && car != '1')
                throw std::invalid_argument("depuisTexte : seuls '0' et '1' sont acceptes");
            g.cellule(static_cast<int>(l), static_cast<int>(c)).setVivante(car == '1');
        }
    }
    return g;
}

Grille TestJeu::simuler(const Grille& initiale, int iterations, Regle& regle) {
    if (iterations < 0) throw std::invalid_argument("Le nombre d'iterations doit etre >= 0");
    VueMuette vue;
    Jeu jeu(initiale, &regle, &vue);
    jeu.lancer(iterations);
    return jeu.grille();
}

bool TestJeu::verifier(const Grille& initiale, const Grille& attendue, int iterations, Regle& regle) {
    return simuler(initiale, iterations, regle) == attendue;
}

bool TestJeu::verifierFichiers(const std::string& fichierInitial, const std::string& fichierAttendu,
                               int iterations, Regle& regle, std::ostream& sortie) {
    const Grille initiale = FichierGrille::charger(fichierInitial);
    const Grille attendue = FichierGrille::charger(fichierAttendu);
    const Grille obtenue = simuler(initiale, iterations, regle);
    const bool egales = (obtenue == attendue);
    if (!egales) {
        sortie << "  grille attendue :\n";
        afficherGrille(sortie, attendue);
        sortie << "  grille obtenue :\n";
        afficherGrille(sortie, obtenue);
    }
    return egales;
}

int TestJeu::executerTous(std::ostream& sortie) {
    const std::vector<Cas> cas = {
        {"Grille vide reste vide",
         {"000", "000", "000"}, {"000", "000", "000"}, 5, true},
        {"Cellule seule : meurt (moins de 2 voisines)",
         {"000", "010", "000"}, {"000", "000", "000"}, 1, true},
        {"Naissance avec exactement 3 voisines (L -> bloc)",
         {"110", "100", "000"}, {"110", "110", "000"}, 1, true},
        {"Bloc : nature morte stable apres 5 iterations",
         {"0000", "0110", "0110", "0000"}, {"0000", "0110", "0110", "0000"}, 5, true},
        {"Clignotant : horizontal -> vertical apres 1 iteration",
         {"00000", "00000", "01110", "00000", "00000"},
         {"00000", "00100", "00100", "00100", "00000"}, 1, true},
        {"Clignotant : periode 2 (retour a l'etat initial)",
         {"00000", "00000", "01110", "00000", "00000"},
         {"00000", "00000", "01110", "00000", "00000"}, 2, true},
        {"Planeur : decale d'une case en diagonale apres 4 iterations",
         {"001000", "000100", "011100", "000000", "000000", "000000"},
         {"000000", "000100", "000010", "001110", "000000", "000000"}, 4, true},
        {"Le test detecte une grille attendue fausse",
         {"00000", "00000", "01110", "00000", "00000"},
         {"00000", "00000", "01110", "00000", "00000"}, 1, false},
    };

    RegleConway regle;
    int echecs = 0;
    for (const Cas& c : cas) {
        try {
            const Grille initiale = depuisTexte(c.initiale);
            const Grille attendue = depuisTexte(c.attendue);
            const bool egales = verifier(initiale, attendue, c.iterations, regle);
            if (egales == c.succesAttendu) {
                sortie << "[OK]    " << c.nom << "\n";
            } else {
                echecs++;
                sortie << "[ECHEC] " << c.nom << "\n  grille attendue :\n";
                afficherGrille(sortie, attendue);
                sortie << "  grille obtenue :\n";
                afficherGrille(sortie, simuler(initiale, c.iterations, regle));
            }
        } catch (const std::exception& e) {
            echecs++;
            sortie << "[ECHEC] " << c.nom << " : exception : " << e.what() << "\n";
        }
    }
    const int total = static_cast<int>(cas.size());
    sortie << "\n" << (total - echecs) << "/" << total << " tests reussis\n";
    return echecs;
}
