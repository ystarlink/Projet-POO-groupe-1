#pragma once
#include "Grille.hpp"
#include "Regle.hpp"
#include "Vue.hpp"

class Jeu {
public:
    Jeu(const Grille& grille, Regle* regle, Vue* vue);
    void lancer(int iterations);     // iterations < 0 : jusqu'à la fermeture de la vue
    void etape();                    // calcule la génération suivante

private:
    Grille grille_;
    Regle* regle_;
    Vue* vue_;
    int generation_;
};
