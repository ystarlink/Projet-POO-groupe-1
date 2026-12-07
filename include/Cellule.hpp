#pragma once
#include "Etat.hpp"

class Cellule { 
    private:
        Etat* etat_;                     // pointe vers EtatVivant ou EtatMort
    public:
        Cellule();                       // morte au départ
        bool estVivante() const;
        void setVivante(bool vivante);
        char symbole() const;
};
