#ifndef ECRAN_H
#define ECRAN_H
#include "Peripherique.h"
#include <rgb_lcd.h>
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
    void afficherEmoji(int colonne, int ligne, byte emoji)
    void setCoulVert(); //fond vert  = plante OK
    void setCoulRouge(); //fond rouge = besoin d'arrosage
    void clignoter(); //clignote en rouge = etat URGENT

    static const byte EMOJI_OK = 0; // smiley content
    static const byte EMOJI_TRISTE = 1; // smiley triste 
    static const byte EMOJI_ALERTE = 2; // point d'exclamation
    static const byte EMOJI_ARBRE = 3; // arbre
    static const byte EMOJI_THERMO = 4; // thermometre
    static const byte EMOJI_GOUTTE = 5; // goutte d'eau
};

#endif