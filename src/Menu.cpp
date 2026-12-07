#include "../include/Menu.hpp"
#include <iostream>
#include <stdexcept>
#include "../include/FichierGrille.hpp"
#include "../include/Jeu.hpp"
#include "../include/RegleConway.hpp"
#include "../include/TestJeu.hpp"
#include "../include/VueConsole.hpp"
#ifdef USE_SFML
#include "../include/VueSFML.hpp"
#endif

Menu::Menu(const std::string& fichierParDefaut) : fichierParDefaut_(fichierParDefaut) {}

void Menu::afficherOptions() const {
    std::cout << "\n===== JEU DE LA VIE =====\n"
              << "  1. Simulation graphique (SFML)\n"
              << "  2. Simulation console (ecrit une iteration par fichier dans <fichier>_out/)\n"
              << "  3. Tests unitaires integres\n"
              << "  4. Test personnalise (grille initiale, grille attendue, iterations)\n"
              << "  0. Quitter\n";
}

std::string Menu::demanderTexte(const std::string& question, const std::string& defaut) const {
    std::cout << question;
    if (!defaut.empty()) std::cout << " [" << defaut << "]";
    std::cout << " : ";
    std::string ligne;
    if (!std::getline(std::cin, ligne)) throw std::runtime_error("Entree standard fermee");

    const std::size_t debut = ligne.find_first_not_of(" \t\r\n");
    if (debut == std::string::npos) return defaut;
    const std::size_t fin = ligne.find_last_not_of(" \t\r\n");
    return ligne.substr(debut, fin - debut + 1);
}

int Menu::demanderEntier(const std::string& question, int defaut) const {
    while (true) {
        const std::string texte = demanderTexte(question, std::to_string(defaut));
        try {
            std::size_t lus = 0;
            const int valeur = std::stoi(texte, &lus);
            if (lus == texte.size()) return valeur;
        } catch (const std::exception&) {
        }
        std::cout << "Nombre invalide, recommencez.\n";
    }
}

void Menu::lancerConsole() const {
    const std::string fichier = demanderTexte("Fichier de la grille", fichierParDefaut_);
    const Grille grille = FichierGrille::charger(fichier);   // erreur immediate si le fichier est invalide
    const int iterations = demanderEntier("Nombre d'iterations", 10);
    if (iterations < 0) throw std::invalid_argument("Le nombre d'iterations doit etre >= 0");

    const std::string dossier = VueConsole::dossierPour(fichier);
    VueConsole vue(dossier);
    RegleConway regle;
    Jeu jeu(grille, &regle, &vue);
    jeu.lancer(iterations);
    std::cout << "\nIterations ecrites dans le dossier " << dossier << "/\n";
}

void Menu::lancerSFML() const {
#ifdef USE_SFML
    const std::string fichier = demanderTexte("Fichier de la grille", fichierParDefaut_);
    const Grille grille = FichierGrille::charger(fichier);   // erreur immediate si le fichier est invalide
    const int iterations = demanderEntier("Nombre d'iterations (-1 : jusqu'a la fermeture de la fenetre)", 100);

    VueSFML vue(grille.hauteur(), grille.largeur());
    RegleConway regle;
    Jeu jeu(grille, &regle, &vue);
    jeu.lancer(iterations);
#else
    std::cout << "Ce programme a ete compile sans SFML (option -DUSE_SFML).\n";
#endif
}

void Menu::lancerTestsIntegres() const {
    std::cout << "\n--- Tests unitaires ---\n";
    TestJeu::executerTous(std::cout);
}

void Menu::lancerTestPersonnalise() const {
    const std::string initial = demanderTexte("Fichier de la grille initiale", fichierParDefaut_);
    const std::string attendu = demanderTexte("Fichier de la grille attendue", "");
    if (attendu.empty()) throw std::invalid_argument("Le fichier de la grille attendue est obligatoire");
    const int iterations = demanderEntier("Nombre d'iterations", 1);
    if (iterations < 0) throw std::invalid_argument("Le nombre d'iterations doit etre >= 0");

    RegleConway regle;
    const bool reussi = TestJeu::verifierFichiers(initial, attendu, iterations, regle, std::cout);
    std::cout << (reussi ? "[OK] la grille obtenue correspond a la grille attendue\n"
                         : "[ECHEC] la grille obtenue differe de la grille attendue\n");
}

void Menu::executer() {
    bool continuer = true;
    while (continuer) {
        afficherOptions();
        try {
            const std::string choix = demanderTexte("Votre choix", "");
            if (choix == "1")      lancerSFML();
            else if (choix == "2") lancerConsole();
            else if (choix == "3") lancerTestsIntegres();
            else if (choix == "4") lancerTestPersonnalise();
            else if (choix == "0") continuer = false;
            else std::cout << "Choix invalide.\n";
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
            if (std::cin.eof()) continuer = false;   // plus rien a lire : on s'arrete
        }
    }
    std::cout << "Au revoir.\n";
}
