#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Serpent.h"

//Fonction qui crée un serpent en renseignant les coordonnées de sa tête
struct serpent * serpent_creer(int x, int y)
{
	struct serpent * res=malloc(sizeof(struct serpent));
	res->x=x;
	res->y=y;


	struct liste * list=liste_creer();
	struct maillon * tete = maillon_creer(1, 42);
	liste_ajouter_maillon_debut(list, tete);

	res->sections=list;

	return res;
}

//Fonction qui détruit un serpent
void serpent_detruire(struct serpent ** snake)
{
	if(*snake!=NULL)
	{
		liste_detruire(&((*snake)->sections));
		free(*snake);
		*snake=NULL;
	}
}

//Fonction qui agrandit le serpent une fois un fruit mangé de façon aléatoire
void serpent_manger_fruit(struct serpent * snake)
{
	//crée un nouveau maillon de taille (1-5) et de couleur (41-47) aléatoire
	struct maillon * m = maillon_creer(rand()%5 + 1, rand()%8 + 40);
	liste_ajouter_maillon_fin(snake->sections, m);

	return;
}
