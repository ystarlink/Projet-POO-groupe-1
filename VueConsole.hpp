#pragma once
#include "Vue.hpp"

class VueConsole : public Vue {
    public:
        void afficher(const Grille& g, int generation) override;
        bool estOuverte() const override;
};
