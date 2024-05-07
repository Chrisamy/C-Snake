#ifndef _SERPENT_H
#define _SERPENT_H
#include "Liste_Section.h"

struct serpent_s{
	int x;
	int y; //coordonnées de la tête du serpent
	
	struct liste_s * sections; //liste chaiînée des sections qui composent le serpent
};

//struct serpent_s * creer_serpent(int x, int y); 

//Fonction qui crée un serpent en renseignant les coordonnées de sa tête et l'adresse de la liste de ses sections
struct serpent_s * serpent_creer(int x, int y, struct liste_s * liste);

//Fonction qui détruit un serpent
void serpent_detruire(struct serpent_s ** snake); 




#endif
