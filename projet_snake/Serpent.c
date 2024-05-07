#include <stdio.h>
#include <stdlib.h>
#include "Serpent.h"

//Fonction qui crée un serpent en renseignant les coordonnées de sa tête
struct serpent_s * serpent_creer(int x, int y, struct liste_s * liste)
{
	struct serpent_s * res=malloc(sizeof(struct serpent_s));
	res->x=x;
	res->y=y;
	
	res->sections=liste;

	return res;
}

//Fonction qui détruit un serpent
void serpent_detruire(struct serpent_s ** snake)
{
	if(*snake!=NULL)
	{
		liste_detruire(&((*snake)->sections));
		free(*snake);
		*snake=NULL;
	}
}


