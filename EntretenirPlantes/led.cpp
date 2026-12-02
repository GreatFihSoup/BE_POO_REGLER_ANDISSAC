#include "led.h"

led::led(int pin, etat e) : Peripherique(pin, e) {
    pin_led= pin;
}

void ecrire (etat_led el) {
    digitalWrite(pin_led, el); 
}