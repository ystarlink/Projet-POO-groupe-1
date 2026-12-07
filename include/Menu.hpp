#pragma once
#include <string>

// Menu interactif lancé au démarrage : choix du mode (SFML, console, tests).
class Menu {
public:
    explicit Menu(const std::string& fichierParDefaut = "grille.txt");
    void executer();

private:
    void afficherOptions() const;
    void lancerSFML() const;
    void lancerConsole() const;
    void lancerTestsIntegres() const;
    void lancerTestPersonnalise() const;

    // Lecture sécurisée : une ligne vide renvoie la valeur par défaut.
    std::string demanderTexte(const std::string& question, const std::string& defaut) const;
    int demanderEntier(const std::string& question, int defaut) const;

    std::string fichierParDefaut_;
};
