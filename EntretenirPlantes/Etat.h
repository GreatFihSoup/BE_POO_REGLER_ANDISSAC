#ifndef ETAT_H
#define ETAT_H

class Etat {
    private :
        enum EtatPlante {
            ETAT_URGENT,
            ETAT_ARROSE,
            ETAT_OK
        };
        EtatPlante EtatAncien;
        EtatPlante EtatActuel;
        
    public :
        void CreationMessage();
        void Comparaison(); //SURCHARGE OPERATEUR ?????
        bool Changement(EtatPlante ancien, EtatPlante actuel);
        void ActionBuzzer(); //PERTINENT OU A LAISSER DANS APPLICATION
        void ActionEcran(); //PERTINENT OU A LAISSER DANS APPLICATION

}

#endif