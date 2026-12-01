#ifndef BUZZER_H
#define BUZZER_H

class Buzzer : public Peripherique { //est un capteur donc herite de classe capteur 
private : 

public:
    Buzzer(int pin);
    void initialiser();
    void arreter(); 
    void melodieVictoire();
    void alarmeArrosage();
    void alarmeUrgent();
    void melodieBoot(); 
};

#endif