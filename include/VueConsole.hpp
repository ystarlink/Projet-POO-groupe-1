#pragma once
#include <string>
#include "Vue.hpp"

// Affiche chaque génération dans le terminal et l'écrit dans un fichier
// <dossier>/iteration_NNNN.txt (même format que le fichier d'entrée).
class VueConsole : public Vue {
    public:
        explicit VueConsole(const std::string& dossierSortie);
        void afficher(const Grille& g, int generation) override;
        bool estOuverte() const override;

        // "grille.txt" -> "grille_out"
        static std::string dossierPour(const std::string& fichierEntree);

    private:
        std::string dossierSortie_;
};
