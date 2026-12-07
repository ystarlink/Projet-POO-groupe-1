#include "../include/Cellule.hpp"
#include "../include/EtatVivant.hpp"
#include "../include/EtatMort.hpp"

// Un seul objet par état, partagé par toutes les cellules
static EtatVivant etatVivant;
static EtatMort etatMort;

Cellule::Cellule() : etat_(&etatMort) {}

bool Cellule::estVivante() const { return etat_->estVivant(); }

void Cellule::setVivante(bool vivante) {
    if (vivante) etat_ = &etatVivant;
    else         etat_ = &etatMort;
}

char Cellule::symbole() const { return etat_->symbole(); }
