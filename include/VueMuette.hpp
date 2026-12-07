#pragma once
#include "Vue.hpp"

// Vue qui n'affiche rien : permet de lancer un Jeu sans interface (tests unitaires).
class VueMuette : public Vue {
public:
    void afficher(const Grille& g, int generation) override;
    bool estOuverte() const override;
};
