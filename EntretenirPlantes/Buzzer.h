#ifndef BUZZER_H
#define BUZZER_H
#include <arduino.h>

class Buzzer : public Peripherique { //est un capteur donc herite de classe capteur 
private : 

public:
    Buzzer(int pin, etat e);
    void arreter(); 
    void melodieVictoire();
    void alarmeArrosage();
    void alarmeUrgent();
    void melodieBoot(); 
};

#endif