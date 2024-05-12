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


	struct liste_section * list1=liste_section_creer();
	struct maillon_section * tete = maillon_section_creer(1, 42);
	liste_section_ajouter_maillon_debut(list1, tete);
	res->sections=list1;

	struct liste_mouv * list2=liste_mouv_creer();
	res->mouvements=list2;

	return res;
}

//Fonction qui détruit un serpent
void serpent_detruire(struct serpent ** snake)
{
	if(*snake!=NULL)
	{
		liste_section_detruire(&((*snake)->sections));
		liste_mouv_detruire(&((*snake)->mouvements));
		free(*snake);
		*snake=NULL;
	}
}

//Fonction qui agrandit le serpent une fois un fruit mangé de façon aléatoire
void serpent_manger_fruit(struct serpent * snake)
{
	//crée un nouveau maillon de taille (1-5) et de couleur (41-47) aléatoire
	struct maillon_section * m = maillon_section_creer(rand()%5 + 1, rand()%7 + 41);
	liste_section_ajouter_maillon_fin(snake->sections, m);

	return;
}


//Fonction qui rajoute au champ liste_mouv une bifurcation
void serpent_oblique(struct serpent * snake, int direction)
{
	if((snake->mouvements->taille==0) || (snake->mouvements->dernier->direction != direction))
	{
		struct maillon_mouv * m = maillon_mouv_creer(snake->x, snake->y, direction);
		liste_mouv_ajouter_maillon_fin(snake->mouvements, m);
	}

	return;
}
