#ifndef CAPTEURLUMINOSITE_H
#define CAPTEURLUMINOSITE_H
#include "../capteur.h"
#include <vector>
using namespace std;

const int ERR_LUMINOSITE_HORS_PLAGE = 3;

// CapteurLuminosite : mesure la lumiere et calcule une moyenne journaliere
class CapteurLuminosite : public Capteur {
private:
    vector<int> historique; // toutes les mesures de la journee
    int         nbMesures;  // nombre de mesures enregistrees

public:
    CapteurLuminosite(int pin);

    void lire();

    void GetLuminosite(); 
    // Enregistre la mesure actuelle dans l'historique
    void enregistrer();

    // Calcule la moyenne de toutes les mesures de la journee
    float getMoyenne();

    // Remet l'historique a zero (a appeler chaque debut de journee)
    void reinitialiser();
};

#endif