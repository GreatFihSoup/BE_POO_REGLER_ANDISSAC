#include "Peripherique.h"

Peripherique::Peripherique(int pin, etat e) {
    this->pin = pin;
    pinMode(pin, etat);
}
