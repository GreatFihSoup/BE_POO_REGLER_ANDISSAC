#ifndef CAPTEUR_HUMIDITE_H
#define CAPTEUR_HUMIDITE_H
#include "Capteur.h"
#include "SHT31.h"

const int Err_val_humidite = 1;
const int Err_val_temp = 2;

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