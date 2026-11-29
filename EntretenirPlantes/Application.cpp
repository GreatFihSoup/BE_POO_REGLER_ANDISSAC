/*********************************************************************
 * @file  Apllication.cpp
 * @author <mettre l'adresse mail ou nom prenom>
 * @brief Fichier source de l'application
 *********************************************************************/
#include "Application.h"
#include "listePlantes.h"
#include "CapteurHumiditeTemp.h"
#include "CapteurLuminosite.h"
#include "Ecran.h"
#include "Buzzer.h"
#include <vector>
using namespace std;


// LED et buzzer geres directement ici (trop simples pour une classe)
#define PIN_LED    2


// Creation des peripheriques
CapteurHumiditeTemp capteur(0);     // SHT31 sur I2C (broche non utilisee)
CapteurLuminosite   lumin(35);      // luminosite sur broche 35
Ecran               ecran(0);       // pin 0 = non utilise (LCD sur I2C)
Buzzer           //   buzzer

// Vecteur de plantes construit depuis listePlantes.h
vector<Plante> plantes;

// Etats possibles
#define ETAT_OK     0
#define ETAT_ARROSE 1
#define ETAT_URGENT 2

// Etat precedent de chaque plante (pour declencher sons/messages au changement)
vector<int> etats;

// Messages de la plante selon son etat
const char* msgs_ok[]     = { "Je me sens bien!", "Merci !!        ", "Super forme !   " };
const char* msgs_arrose[] = { "J'ai soif...    ", "Arrose-moi !    ", "Pitie...        " };
const char* msgs_urgent[] = { "AU SECOURS !!!  ", "Je meurs...     ", "VITE !!         " };

// Compteur de cycles pour enregistrer la luminosite toutes les N boucles
int cyclesLumin = 0;
#define ENREGISTRER_LUMIN_TOUS_LES 10 // toutes les 10 boucles (~50 secondes)

// Dernier message affiche par la plante (conserve entre les deux ecrans)
const char* dernierMsg = "Je me sens bien!";


void setup() {
    pinMode(PIN_LED,    OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);

    // Initialisation des peripheriques
    ecran.initialiser();
    capteur.initialiser(); // demarre le SHT31 en I2C
    lumin.initialiser();   // analogRead, pas besoin de config speciale

    // Remplissage du vecteur depuis le tableau listePlantes.h
    for (int i = 0; i < NB_PLANTES; i++) {
        plantes.push_back(listePlantes[i]);
        etats.push_back(ETAT_OK);
    }

    randomSeed(analogRead(0));

    // Jingle de demarrage
    melodieBoot();
}

void loop() {
    try {
        // --- Lecture des capteurs ---
        capteur.lire();
        lumin.lire();

        float hum  = capteur.getValeur();
        float temp = capteur.getTemperature();
        float lux  = lumin.getValeur();

        // Enregistrement de la luminosite toutes les N boucles
        cyclesLumin++;
        if (cyclesLumin >= ENREGISTRER_LUMIN_TOUS_LES) {
            lumin.enregistrer();
            cyclesLumin = 0;
        }

        float moyLumin = lumin.getMoyenne();

        // --- Boucle sur les plantes ---
        for (int i = 0; i < plantes.size(); i++) {

            // Determine le nouvel etat humidite
            int nouvelEtat;
            if (capteur < plantes[i].seuilHumidite / 2)  nouvelEtat = ETAT_URGENT;
            else if (capteur < plantes[i].seuilHumidite) nouvelEtat = ETAT_ARROSE;
            else                                          nouvelEtat = ETAT_OK;

            bool changement = (nouvelEtat != etats[i]);

            if (changement) {
                if (nouvelEtat == ETAT_OK)     melodieVictoire();
                if (nouvelEtat == ETAT_ARROSE) alarmeArrosage();
                if (nouvelEtat == ETAT_URGENT) alarmeUrgent();
                etats[i] = nouvelEtat;
            }

            // Choix du message (mis a jour uniquement au changement d'etat)
            if (changement) {
                int idx = random(3);
                if (nouvelEtat == ETAT_OK)     dernierMsg = msgs_ok[idx];
                if (nouvelEtat == ETAT_ARROSE) dernierMsg = msgs_arrose[idx];
                if (nouvelEtat == ETAT_URGENT) dernierMsg = msgs_urgent[idx];
            }

            // Couleur du fond selon l'etat
            if (nouvelEtat == ETAT_URGENT) {
                digitalWrite(PIN_LED, HIGH);
                ecran.clignoter();
            } else if (nouvelEtat == ETAT_ARROSE) {
                digitalWrite(PIN_LED, HIGH);
                ecran.setOrange();
            } else {
                digitalWrite(PIN_LED, LOW);
                noTone(PIN_BUZZER);
                ecran.setVert();
            }

            // â•â• ECRAN 1 : nom + logo + jauge humidite â•â•
            // Ligne 1 : "Tomate      [OK]"  ou  "Tomate     [!!!]"
            // Ligne 2 : "[â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆ--] 78%"
            ecran.afficherBarre(plantes[i].nom, hum, plantes[i].seuilHumidite);
            // Logo en fin de ligne 1
            lcd.setCursor(14, 0);
            if (nouvelEtat == ETAT_URGENT) {
                lcd.write(byte(Ecran::LOGO_ALERTE));
                lcd.write(byte(Ecran::LOGO_ALERTE));
            } else if (nouvelEtat == ETAT_ARROSE) {
                lcd.write(byte(Ecran::LOGO_TRISTE));
                lcd.write(byte(Ecran::LOGO_GOUTTE));
            } else {
                lcd.print(" ");
                lcd.write(byte(Ecran::LOGO_OK));
            }
            delay(2500);

            // â•â• ECRAN 2 : luminosite + temperature + message plante â•â•
            // Ligne 1 : "Lum:68% T:22" + logo thermometre
            // Ligne 2 : message de la plante (tronque a 16 chars)
            {
                string l1 = "Lum:" + to_string((int)moyLumin)
                          + "% T:"  + to_string((int)temp) + "C";
                // Remplir jusqu'a 15 chars pour laisser place au logo
                while (l1.length() < 15) l1 += " ";
                ecran.afficher(l1, dernierMsg);
                lcd.setCursor(15, 0);
                lcd.write(byte(Ecran::LOGO_THERMO));
            }
            delay(2500);
        }

    } catch (int erreur) {
        digitalWrite(PIN_LED, HIGH);
        alarmeUrgent();
        ecran.setRouge();
        switch (erreur) {
            case ERR_HUMIDITE_HORS_PLAGE:
                ecran.afficher("Erreur capteur", "Hum hors plage!");
                break;
            case ERR_TEMPERATURE_HORS_PLAGE:
                ecran.afficher("Erreur capteur", "Temp hors plage!");
                break;
            case ERR_LUMINOSITE_HORS_PLAGE:
                ecran.afficher("Erreur capteur", "Lux hors plage!");
                break;
            default:
                ecran.afficher("Erreur capteur", "Erreur inconnue!");
        }
        lcd.setCursor(15, 1);
        lcd.write(byte(Ecran::LOGO_ALERTE));
    }
}

Application::Application()
{
  // Code
  ; 
}
  
Application::~Application()
{
  // Code
  ;
}  

void Application::init(void)
{
  // Code
    ;
}


void Application::run(void)
{
  // Code
    ;
}
