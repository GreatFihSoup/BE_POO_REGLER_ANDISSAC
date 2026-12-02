/*********************************************************************
 * @file  Apllication.cpp
 * @author <mettre l'adresse mail ou nom prenom>
 * @brief Fichier source de l'application
 *********************************************************************/
#include "Application.h"
#include "ListePlantes.h"
#include "src/Peripheriques/Capteurs/Capteur_humidite.h"
#include "src/Peripheriques/Capteurs/Capteur_luminosite.h"
#include "src/Peripheriques/Ecran.h"
#include "src/Peripheriques/Buzzer.h"

// Definir pin LED


// Creation des peripheriques, faire fonction
CapteurHumidite    CapteurHum(0);     // SHT31 sur I2C (broche non utilisee)
CapteurLuminosite  CapteurLum(35);      // luminosite sur broche 35
Ecran              Ecran(0);       // pin 0 = non utilise (LCD sur I2C)
Buzzer             Buzzer(4); //   buzzer

// Compteur de cycles pour enregistrer nvlle valeur luminosite toutes les N boucles
int cyclesLum = 0;
#define Nmax_boucles 10 // toutes les 10 boucles (~50 secondes)

// Messages de la plante selon son etat
const char* msg_ok[]     = {"Je me sens bien!", "Merci !!", "Super forme !"};
const char* msg_arrose[] = {"J'ai soif...", "Arrose-moi !", "Pitie..."};
const char* msg_urgent[] = {"AU SECOURS !!!", "Je meurs...", "VITE !!"};
// Dernier message affiche par la plante (conserve entre les deux ecrans)
const char* dernierMsg = "Je me sens bien!";

int AncienEtatHum = ETAT_OK;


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
    //mettre pin de la led en mode output 
    led.initialiser();

    // Initialisation des peripheriques 
    //initialise ecran et creer les emojis
    Ecran.initialiser();

    // Jingle de demarrage
    Buzzer.melodieBoot();
    
    //Plante du pot a surveiller, choisie random car pas de vraies plantes
    this->p = listePlantes[random(nb_plantes)]; //CODE ARDUINO
}


void Application::run(void) //FAIRE LA PARTIE TEMPERATURE (MINTEMP,MAXTEMP) ET CREER DES FONCTIONS POUR ALLEGER LE RUN
{
try {
    //Lire les donnees des capteurs
    CapteurLum.lire();
    CapteurHum.lire(); 

    //Recuperer donnees dans variables
    float hum  = CapteurHum.GetHumidite();
    float temp = CapteurHum.GetTemperature();
    float lum  = CapteurLum.getValeur();

    // Enregistrement de la luminosite toutes les N boucles
    cyclesLum++;
    if (cyclesLum >= Nmax_boucles) {
        CapteurLum.enregistrer();
        cyclesLum = 0;rgb_lcd lcd;
    }

    //On enregistre la moyenne des mesures de luminosite
    float moyLum = CapteurLum.getMoyenne();

        // Determine letat d'humidite de la plante
    int nouvelEtatHum;
    if (hum < p.seuilHum / 2)  
        nouvelEtatHum = ETAT_URGENT;
    else if (hum < p.seuilHum) 
        nouvelEtatHum = ETAT_ARROSE;
    else   
        nouvelEtatHum = ETAT_OK;

    bool changement = (nouvelEtatHum != AncienEtatHum);

    //Emettre son en fonction du chgt detat
    if (changement) {
        if (nouvelEtatHum == ETAT_OK)     
            Buzzer.melodieVictoire();
        if (nouvelEtatHum == ETAT_ARROSE) 
            Buzzer.alarmeArrosage();
        if (nouvelEtatHum == ETAT_URGENT) 
            Buzzer.alarmeUrgent();
        AncienEtatHum = nouvelEtatHum;
    }

    // Choix du message (mis a jour uniquement au changement d'etat)
    if (changement) {
        int num = random(3); //CODE ARDUINO
        if (nouvelEtatHum == ETAT_OK) {   
            dernierMsg = msg_ok[num];
        }
        if (nouvelEtatHum == ETAT_ARROSE) {
            dernierMsg = msg_arrose[num];
        }
        if (nouvelEtatHum == ETAT_URGENT) {
            dernierMsg = msg_urgent[num];
        }
    }

    // Couleur du fond selon l'etat
    if (nouvelEtatHum == ETAT_URGENT) {
        digitalWrite(PIN_LED, HIGH); //CODE ARDUINO
        Ecran.clignoter();
    } 
    else if (nouvelEtatHum == ETAT_ARROSE) {
        digitalWrite(PIN_LED, HIGH); //CODE ARDUINO
        Ecran.setCoulRouge();
    } 
    else {
        digitalWrite(PIN_LED, LOW);
        Buzzer.arreter();
        Ecran.setCoulVert();
    }


    // ECRAN 1 : nom + logo + jauge humidite 
    Ecran.afficher("Nom:" + p.nom + "Hum:" +  to_string((int)hum), "SeuilHum:" +  to_string((int)p.seuilHum));
    // Logo en fin de ligne 1
    if (nouvelEtatHum == ETAT_URGENT) {
        Ecran.afficherEmoji(14,0,Ecran::EMOJI_ALERTE);
        Ecran.afficherEmoji(15,0,Ecran::EMOJI_ALERTE);
    } 
    else if (nouvelEtatHum == ETAT_ARROSE) {
        Ecran.afficherEmoji(14,0,Ecran::EMOJI_TRISTE);
        Ecran.afficherEmoji(15,0,Ecran::EMOJI_GOUTTE);
    } 
    else {
        Ecran.afficherEmoji(14,0,Ecran::EMOJI_OK);
    }
        
    delay(2500); //CODE ARDUINO

    //ECRAN 2 : luminosite + temperature + message plante
    // Ligne 1 : "Lum:68% T:22" + logo thermometre
    // Ligne 2 : message de la plante (tronque a 16 chars)
    string l1 = "Lum:" + to_string((int)moyLum)+ "%T:"  + to_string((int)temp) + "C°";

    // Remplir jusqu'a 15 chars pour laisser place au logo
    while (l1.length() < 15) l1 += " ";
        Ecran.afficher(l1, dernierMsg);
    Ecran.afficherEmoji(15,0,Ecran::EMOJI_THERMO);
        
    delay(2500);

} 

catch (int erreur) {
    digitalWrite(PIN_LED, HIGH); //CODE ARDUINO
    Buzzer.alarmeUrgent();
    Ecran.setCoulRouge();
    switch (erreur) {
        case ERR_VAL_HUM:
            Ecran.afficher("Erreur capteur", "Hum hors plage!");
            break;
        case ERR_VAL_TEMP:
            Ecran.afficher("Erreur capteur", "Temp hors plage!");
            break;
        case ERR_VAL_LUM:
            Ecran.afficher("Erreur capteur", "Lum hors plage!");
            break;
        default:
            Ecran.afficher("Erreur capteur", "Erreur inconnue!");
    }
    Ecran.afficherEmoji(15,1,Ecran::EMOJI_ALERTE);
}
}
