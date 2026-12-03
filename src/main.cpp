#include <iostream>
#include <string>
#include "../include/Jeu.hpp"
#include "../include/FichierGrille.hpp"
#include "../include/RegleConway.hpp"
#include "../include/VueConsole.hpp"
#ifdef USE_SFML
#include "../include/VueSFML.hpp"
#endif

// Usage : ./jeu fichier.txt [console|sfml] [iterations]
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage : " << argv[0] << " fichier.txt [console|sfml] [iterations]\n";
        return 1;
    }
    std::string mode = (argc > 2) ? argv[2] : "console";
    int iterations = (argc > 3) ? std::stoi(argv[3]) : 10;

    Grille grille = FichierGrille::charger(argv[1]);
    if (grille.hauteur() == 0) {
        std::cout << "Fichier introuvable ou invalide\n";
        return 1;
    }

    RegleConway regle;
    if (mode == "sfml") {
#ifdef USE_SFML
        VueSFML vue(grille.hauteur(), grille.largeur());
        Jeu jeu(grille, &regle, &vue);
        jeu.lancer(iterations);
#else
        std::cout << "Compile sans SFML (voir README)\n";
#endif
    } else {
        VueConsole vue;
        Jeu jeu(grille, &regle, &vue);
        jeu.lancer(iterations);
    }
    return 0;
}
