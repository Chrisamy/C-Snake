#ifndef _SERPENT_H
#define _SERPENT_H
#include "Liste_Section.h"

struct serpent{
	int x;
	int y; //coordonnées de la tête du serpent
	
	struct liste * sections; //liste chaiînée des sections qui composent le serpent
};

//Fonction qui crée un serpent en renseignant les coordonnées de sa tête et l'adresse de la liste de ses sections
struct serpent * serpent_creer(int x, int y);

//Fonction qui détruit un serpent
void serpent_detruire(struct serpent ** snake); 


//Fonction qui agrandit le serpent une fois un fruit mangé de façon aléatoire
void serpent_manger_fruit(struct serpent * snake);




#endif
