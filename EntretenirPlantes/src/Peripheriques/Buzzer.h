#ifndef BUZZER_H
#define BUZZER_H

class Buzzer : public Peripherique { //est un capteur donc herite de classe capteur 
private : 

public:
    void melodieVictoire();
    void alarmeArrosage();
    void alarmeUrgent();
    void melodieBoot(); 
};

#endif