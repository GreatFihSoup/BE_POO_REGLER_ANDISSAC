#ifndef CAPTEUR_H
#define CAPTEUR_H
#include "../Peripherique.h"

//Codes d'erreur
#define ERR_VAL_HUM  1
#define ERR_VAL_TEMP 2
#define ERR_VAL_LUM 3

class Capteur : public Peripherique {
protected:
    float valeur; // derniere valeur lue par le capteur

public:
    Capteur(int pin);

    //chaque capteur redefinit sa propre facon de lire
    virtual void lire() = 0;

    float getValeur();
};

#endif
