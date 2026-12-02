#ifndef ECRAN_H
#define ECRAN_H
#include "../Peripherique.h"
#include <arduino.h>
#include <Wire.h>
#include "rgb_lcd.h" //partir exemple 
#include <string>
using namespace std;

class Ecran : public Peripherique {
private:
    rgb_lcd lcd; 

    // Cree emojis
    void creerEmojis();

public:
    Ecran(int pin);
    void initialiser();
    void afficher(string ligne1, string ligne2);
    void afficherEmoji(int colonne, int ligne, int emoji);
    void setCoulVert(); //fond vert  = plante OK
    void setCoulRouge(); //fond rouge = besoin d'arrosage
    void clignoter(); //clignote en rouge = etat URGENT

    static const int EMOJI_OK = 0;
    static const int EMOJI_TRISTE = 1;
    static const int EMOJI_ALERTE = 2;
    static const int EMOJI_ARBRE = 3;
    static const int EMOJI_THERMO = 4;
    static const int EMOJI_GOUTTE = 5;
};

#endif