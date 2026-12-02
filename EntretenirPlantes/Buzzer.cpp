#include "Buzzer.h"

Buzzer::Buzzer(int pin, etat e) : Peripherique(pin, e) {}

void Buzzer::arreter() { 
    noTone(pin); 
}

// tout va bien!
void melodieVictoire() {
    tone(pin, 262); 
    delay(180); //Do
    noTone(pin);    
    delay(50);
    tone(pin, 330); 
    delay(180); //Mi
    noTone(pin);    
    delay(50);
    tone(pin, 392); 
    delay(350); //Sol
    noTone(pin);
}

// attention, arroser bientot
void alarmeArrosage() {
    tone(pin, 494); 
    delay(150); //Si
    noTone(pin);    
    delay(30);
    tone(pin, 440); 
    delay(150); //La
    noTone(pin);    
    delay(30);
    tone(pin, 392); 
    delay(150); //Sol
    noTone(pin);    
    delay(30);
    tone(pin, 349); 
    delay(300); //Fa 
    noTone(pin);
}

// AU SECOURS !!!!!!!!!!!!
void alarmeUrgent() {
    for (int i = 0; i < 5; i++) {
        tone(pin, 1400); 
        delay(120);
        noTone(pin);     
        delay(60);
    }
    // Sirene finale 
    for (int f = 1400; f > 800; f -= 50) {
        tone(pin, f); 
        delay(20);
    }
    noTone(pin);
}

// Jingle de demarrage 
void melodieBoot() {
    int notes[] = {262, 294, 330, 349, 392};
    for (int i = 0; i < 5; i++) {
        tone(pin, notes[i]); 
        delay(120);
        noTone(pin);         
        delay(30);
    }
}
