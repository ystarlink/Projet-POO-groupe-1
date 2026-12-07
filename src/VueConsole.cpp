#include "../include/VueConsole.hpp"
#include "../include/FichierGrille.hpp"
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

std::string VueConsole::dossierPour(const std::string& fichierEntree) {
    return fs::path(fichierEntree).stem().string() + "_out";
}

VueConsole::VueConsole(const std::string& dossierSortie) : dossierSortie_(dossierSortie) {
    std::error_code erreur;
    fs::create_directories(dossierSortie_, erreur);
    if (erreur)
        throw std::runtime_error("Impossible de creer le dossier " + dossierSortie_ + " : " +
                                 erreur.message());

    // on supprime uniquement les anciens fichiers iteration_*.txt (autre execution)
    std::error_code ignore;
    for (const fs::directory_entry& entree : fs::directory_iterator(dossierSortie_, ignore)) {
        const std::string nom = entree.path().filename().string();
        if (nom.rfind("iteration_", 0) == 0 && entree.path().extension() == ".txt")
            fs::remove(entree.path(), ignore);
    }
}

void VueConsole::afficher(const Grille& g, int generation) {
    std::cout << "\n=== Generation " << generation << " ===\n";
    for (int l = 0; l < g.hauteur(); l++) {
        for (int c = 0; c < g.largeur(); c++)
            std::cout << g.cellule(l, c).symbole() << " ";
        std::cout << "\n";
    }

    std::ostringstream nom;
    nom << "iteration_" << std::setw(4) << std::setfill('0') << generation << ".txt";
    FichierGrille::sauvegarder(g, (fs::path(dossierSortie_) / nom.str()).string());
}

bool VueConsole::estOuverte() const { return true; }
