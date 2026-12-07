#include "../include/Jeu.hpp"
#include <stdexcept>

Jeu::Jeu(const Grille& grille, Regle* regle, Vue* vue)
    : grille_(grille), regle_(regle), vue_(vue), generation_(0) {
    if (regle_ == nullptr || vue_ == nullptr)
        throw std::invalid_argument("Jeu : la regle et la vue sont obligatoires");
}

void Jeu::etape() {
    Grille suivante(grille_.hauteur(), grille_.largeur());
    for (int l = 0; l < grille_.hauteur(); l++)
        for (int c = 0; c < grille_.largeur(); c++)
            suivante.cellule(l, c).setVivante(regle_->prochainEtat(grille_, l, c));
    grille_ = suivante;
    generation_++;
}

void Jeu::lancer(int iterations) {
    vue_->afficher(grille_, generation_);
    for (int i = 0; (iterations < 0 || i < iterations) && vue_->estOuverte(); i++) {
        etape();
        vue_->afficher(grille_, generation_);
    }
}

const Grille& Jeu::grille() const { return grille_; }
