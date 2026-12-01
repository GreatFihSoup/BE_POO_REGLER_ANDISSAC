/*********************************************************************
 * @file  Apllication.cpp
 * @author <mettre l'adresse mail ou nom prenom>
 * @brief Fichier source de l'application
 *********************************************************************/
#include "Application.h"
#include "listePlantes.h"
#include "Capteur_humidite.h"
#include "Capteur_luminosite.h"
#include "Ecran.h"
#include "Buzzer.h"
#include <vector>
using namespace std;


// Definir pin LED
#define PIN_LED    2


// Creation des peripheriques
Capteur_humidite    CapteurHum(0);     // SHT31 sur I2C (broche non utilisee)
Capteur_luminosite  CapteurLum(35);      // luminosite sur broche 35
Ecran               Ecran(0);       // pin 0 = non utilise (LCD sur I2C)
Buzzer              Buzzer(4) //   buzzer

// Vecteur de plantes construit depuis listePlantes.h
vector<Plante> Plantes;

// Etats possibles de la plante
#define ETAT_OK     0
#define ETAT_ARROSE 1
#define ETAT_URGENT 2

// Etat precedent de chaque plante (pour declencher sons/messages au changement detat)
vector<int> Etat;

// Messages de la plante selon son etat
const char* msg_ok[]     = {"Je me sens bien!", "Merci !!", "Super forme !"};
const char* msg_arrose[] = {"J'ai soif...", "Arrose-moi !", "Pitie..."};
const char* msg_urgent[] = {"AU SECOURS !!!", "Je meurs...", "VITE !!"};

// Compteur de cycles pour enregistrer la luminosite toutes les N boucles
int cyclesLum = 0;
#define ENREGISTRER_LUM_TOUS_LES 10 // toutes les 10 boucles (~50 secondes)

// Dernier message affiche par la plante (conserve entre les deux ecrans)
const char* dernierMsg = "Je me sens bien!";


void setup() {
    pinMode(PIN_LED, OUTPUT);

    // Initialisation des peripheriques
    Ecran.initialiser();
    CapteurHum.initialiser(); 
    CapteurLum.initialiser();  

    // Remplissage du vecteur depuis le tableau listePlantes.h
    for (int i = 0; i < NB_PLANTES; i++) {
        plantes.push_back(listePlantes[i]);
        etats.push_back(ETAT_OK);
    }

    randomSeed(analogRead(0));

    // Jingle de demarrage
    Buzzer.melodieBoot();
}

void loop() {
    try {
        // --- Lecture des capteurs ---
        CapteurHum.lire();
        CapteurLum.lire();

        float hum  = CapteurHum.GetHumidite();
        float temp = CapteurHum.GetTemperature();
        float lux  = CapteurLum.getValeur();

        // Enregistrement de la luminosite toutes les N boucles
        cyclesLumin++;
        if (cyclesLum >= ENREGISTRER_LUM_TOUS_LES) {
            CapteurLum.enregistrer();
            cyclesLum = 0;
        }

        float moyLum = CapteurLum.getMoyenne();

        // --- Boucle sur les plantes ---
        for (int i = 0; i < plantes.size(); i++) {

            // Determine le nouvel etat humidite
            int nouvelEtat;
            if (capteur < plantes[i].seuilHumidite / 2)  nouvelEtat = ETAT_URGENT;
            else if (capteur < plantes[i].seuilHumidite) nouvelEtat = ETAT_ARROSE;
            else                                          nouvelEtat = ETAT_OK;

            bool changement = (nouvelEtat != etats[i]);

            if (changement) {
                if (nouvelEtat == ETAT_OK)     
                    Buzzer.melodieVictoire();
                if (nouvelEtat == ETAT_ARROSE) 
                    Buzzer.alarmeArrosage();
                if (nouvelEtat == ETAT_URGENT) 
                    Buzzer.alarmeUrgent();
                etats[i] = nouvelEtat;
            }

            // Choix du message (mis a jour uniquement au changement d'etat)
            if (changement) {
                int idx = random(3);
                if (nouvelEtat == ETAT_OK) {   
                    dernierMsg = msgs_ok[idx];
                }
                if (nouvelEtat == ETAT_ARROSE) {
                    dernierMsg = msgs_arrose[idx];
                }
                if (nouvelEtat == ETAT_URGENT) {
                    dernierMsg = msgs_urgent[idx];
                }
            }

            // Couleur du fond selon l'etat
            if (nouvelEtat == ETAT_URGENT) {
                digitalWrite(PIN_LED, HIGH);
                Ecran.clignoter();
            } else if (nouvelEtat == ETAT_ARROSE) {
                digitalWrite(PIN_LED, HIGH);
                Ecran.setOrange();
            } else {
                digitalWrite(PIN_LED, LOW);
                Buzzer.arreter();
                Ecran.setVert();
            }

            // â•â• ECRAN 1 : nom + logo + jauge humidite â•â•
            // Ligne 1 : "Tomate      [OK]"  ou  "Tomate     [!!!]"
            // Ligne 2 : "[â–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆâ–ˆ--] 78%"
            Ecran.afficherBarre(plantes[i].nom, hum, plantes[i].seuilHumidite);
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
                Ecran.afficher(l1, dernierMsg);
                lcd.setCursor(15, 0);
                lcd.write(byte(Ecran::LOGO_THERMO));
            }
            delay(2500);
        }

    } catch (int erreur) {
        digitalWrite(PIN_LED, HIGH);
        Buzzer.alarmeUrgent();
        Ecran.setRouge();
        switch (erreur) {
            case ERR_HUMIDITE_HORS_PLAGE:
                Ecran.afficher("Erreur capteur", "Hum hors plage!");
                break;
            case ERR_TEMPERATURE_HORS_PLAGE:
                Ecran.afficher("Erreur capteur", "Temp hors plage!");
                break;
            case ERR_LUMINOSITE_HORS_PLAGE:
                Ecran.afficher("Erreur capteur", "Lux hors plage!");
                break;
            default:
                Ecran.afficher("Erreur capteur", "Erreur inconnue!");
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
