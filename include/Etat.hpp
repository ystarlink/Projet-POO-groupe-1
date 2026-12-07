#pragma once

class Etat {                       // classe abstraite
public:
    virtual ~Etat() {}
    virtual bool estVivant() const = 0;
    virtual char symbole() const = 0;
};
