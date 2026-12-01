#ifndef CAPTEUR_HUMIDITE_H
#define CAPTEUR_HUMIDITE_H
#include "../capteur.h"
#include "SHT31.h"

enum EtatSeuil {SEUIL_OK, HUMIDITE_BASSE, TEMP_BASSE, TEMP_HAUTE};

class CapteurHumidite : public Capteur { //est un capteur donc herite de classe capteur 
private : 
    float temperature;
    float humidite; 

public:
    CapteurHumidite(int pin);

    //on réecrit la fonction lire()
    void lire() override;

    float GetHumidite();
    float GetTemperature();
    EtatSeuil VerifierSeuils(float seuilHumidite, float minTemp, float maxTemp);
};

#endif