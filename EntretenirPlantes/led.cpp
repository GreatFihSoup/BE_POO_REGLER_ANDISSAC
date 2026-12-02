#include "led.h"

led::led(int pin, etat e) : Peripherique(pin, e) {}

void ecrire (int pin, etat_led el) {
    digitalWrite(pin, el); 
}