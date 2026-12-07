#pragma once
#include <SFML/Graphics.hpp>
#include "Vue.hpp"

class VueSFML : public Vue {
public:
    VueSFML(int hauteur, int largeur, int taille = 15);
    void afficher(const Grille& g, int generation) override;
    bool estOuverte() const override;

private:
    int taille_;
    sf::RenderWindow fenetre_;
};
