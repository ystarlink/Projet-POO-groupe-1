#include "VueSFML.hpp"

VueSFML::VueSFML(int hauteur, int largeur, int taille)
    : taille_(taille),
      fenetre_(sf::VideoMode(largeur * taille, hauteur * taille), "Jeu de la vie") {}

void VueSFML::afficher(const Grille& g, int generation) {
    sf::Event e;
    while (fenetre_.pollEvent(e))
        if (e.type == sf::Event::Closed) fenetre_.close();

    fenetre_.setTitle("Generation " + std::to_string(generation));
    fenetre_.clear(sf::Color::Black);

    sf::RectangleShape carre(sf::Vector2f(taille_ - 1, taille_ - 1));
    for (int l = 0; l < g.hauteur(); l++)
        for (int c = 0; c < g.largeur(); c++) {
            carre.setPosition(c * taille_, l * taille_);
            if (g.cellule(l, c).estVivante()) carre.setFillColor(sf::Color::Green);
            else                              carre.setFillColor(sf::Color(50, 50, 50));
            fenetre_.draw(carre);
        }
    fenetre_.display();
    sf::sleep(sf::milliseconds(150));
}

bool VueSFML::estOuverte() const { return fenetre_.isOpen(); }
