/*********************************************************************
 * @file  Application.h
 * @author Heloise Regler et Lena Andissac
 * @brief Fichier header de l'application
 *********************************************************************/
#ifndef APPLICATION_H_
#define APPLICATION_H_
#include "Plante.h" //on a le droit?

class Application
{
  private : 
    Plante p{"Temporaire",0.0,0.0,0.0,0.0}; 

  public :
    Application();
    ~Application();    
    void init(void);
    void run(void);

};
#endif