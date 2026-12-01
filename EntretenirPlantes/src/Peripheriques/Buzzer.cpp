#include "Buzzer.h"

Buzzer::Buzzer(int pin) : Peripherique(pin) {}

void Buzzer::initialiser() {
    pinMode(_pin, OUTPUT);
}

void Buzzer::arreter() { 
    noTone(_pin); 
}

// tout va bien!
void melodieVictoire() {
    tone(PIN_BUZZER, 262); 
    delay(180); //Do
    noTone(PIN_BUZZER);    
    delay(50);
    tone(PIN_BUZZER, 330); 
    delay(180); //Mi
    noTone(PIN_BUZZER);    
    delay(50);
    tone(PIN_BUZZER, 392); 
    delay(350); //Sol
    noTone(PIN_BUZZER);
}

// attention, arroser bientot
void alarmeArrosage() {
    tone(PIN_BUZZER, 494); 
    delay(150); //Si
    noTone(PIN_BUZZER);    
    delay(30);
    tone(PIN_BUZZER, 440); 
    delay(150); //La
    noTone(PIN_BUZZER);    
    delay(30);
    tone(PIN_BUZZER, 392); 
    delay(150); //Sol
    noTone(PIN_BUZZER);    
    delay(30);
    tone(PIN_BUZZER, 349); 
    delay(300); //Fa 
    noTone(PIN_BUZZER);
}

// AU SECOURS !!!!!!!!!!!!
void alarmeUrgent() {
    for (int i = 0; i < 5; i++) {
        tone(PIN_BUZZER, 1400); 
        delay(120);
        noTone(PIN_BUZZER);     
        delay(60);
    }
    // Sirene finale 
    for (int f = 1400; f > 800; f -= 50) {
        tone(PIN_BUZZER, f); 
        delay(20);
    }
    noTone(PIN_BUZZER);
}

// Jingle de demarrage 
void melodieBoot() {
    int notes[] = {262, 294, 330, 349, 392};
    for (int i = 0; i < 5; i++) {
        tone(PIN_BUZZER, notes[i]); 
        delay(120);
        noTone(PIN_BUZZER);         
        delay(30);
    }
}
