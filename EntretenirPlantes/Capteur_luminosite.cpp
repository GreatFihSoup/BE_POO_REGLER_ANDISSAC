#include "CapteurLuminosite.h"
#include <Arduino.h>

Capteur_luminosite::CapteurLuminosite(int pin, etat e) : Capteur(pin, e) {
    nbMesures = 0;
}

void Capteur_luminosite::lire() {
    int raw = analogRead(pin);
    valeur = raw / 4095.0 * 100.0; // luminosite en % (0=nuit, 100=plein soleil)

    if (valeur < 0 || valeur > 100)
        throw ERR_LUMINOSITE_HORS_PLAGE;
}

void Capteur_luminosite::GetLuminosite() {
    return valeur; 
}

// Ajoute la valeur courante dans l'historique
void Capteur_luminosite::enregistrer() {
    historique.push_back((int)valeur);
    nbMesures++;
}

// Calcule la moyenne de toutes les mesures enregistrees
float Capteur_luminosite::getMoyenne() {
    if (nbMesures == 0) return 0;
    int total = 0;
    for (int i = 0; i < nbMesures; i++) {
        total += historique[i];
    }
    return (float)total / nbMesures;
}

// Remet l'historique a zero pour une nouvelle journee
void Capteur_luminosite::reinitialiser() {
    historique.clear();
    nbMesures = 0;
}