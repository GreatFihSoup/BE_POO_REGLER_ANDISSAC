#ifndef LED_H
#define LED_H"

class led : public Peripherique { //est un capteur donc herite de classe capteur 
private : 
    int pin_led=-1;

public:
    enum etat_led {
        HIGH, 
        LOW
    };
    led(int pin, etat e);
    void ecrire(int pin, etat_led el);
};

#endif