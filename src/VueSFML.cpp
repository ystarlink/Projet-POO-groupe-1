#include "../include/VueSFML.hpp"
#include <optional>
#include <string>

VueSFML::VueSFML(int hauteur, int largeur, int taille)
    : taille_(taille),
      fenetre_(sf::VideoMode({static_cast<unsigned int>(largeur * taille),
                              static_cast<unsigned int>(hauteur * taille)}),
               "Jeu de la vie") {}

void VueSFML::afficher(const Grille& g, int generation) {
    // SFML 3 : pollEvent() renvoie un std::optional<sf::Event>
    while (const std::optional evenement = fenetre_.pollEvent())
        if (evenement->is<sf::Event::Closed>()) fenetre_.close();

    fenetre_.setTitle("Generation " + std::to_string(generation));
    fenetre_.clear(sf::Color::Black);

    const float cote = static_cast<float>(taille_ - 1);
    sf::RectangleShape carre(sf::Vector2f(cote, cote));
    for (int l = 0; l < g.hauteur(); l++)
        for (int c = 0; c < g.largeur(); c++) {
            // SFML 3 : setPosition prend un sf::Vector2f
            carre.setPosition(sf::Vector2f(static_cast<float>(c * taille_),
                                           static_cast<float>(l * taille_)));
            if (g.cellule(l, c).estVivante()) carre.setFillColor(sf::Color::Green);
            else                              carre.setFillColor(sf::Color(50, 50, 50));
            fenetre_.draw(carre);
        }
    fenetre_.display();
    sf::sleep(sf::milliseconds(150));
}

bool VueSFML::estOuverte() const { return fenetre_.isOpen(); }
