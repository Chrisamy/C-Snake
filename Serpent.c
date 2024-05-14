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
	//On genere une couleur aléatoire
	int couleur;
	do{
		couleur=rand()%6 + 42;
	}while((couleur==42) || (couleur==45));

	//Si la couleur correspond a la section correspondant à la queue du serpent, on incremente sa taille
	if(couleur==snake->sections->dernier->couleur){
		snake->sections->dernier->taille++;
	}

	//sinon, on crée une nouvelle section de taille 1 de la couleur générée
	else{ 
		struct maillon_section * m = maillon_section_creer(1, couleur);
		liste_section_ajouter_maillon_fin(snake->sections, m);
		serpent_oblique(snake, snake->mouvements->premier->direction);
	}

	return;
}

//Fonction qui renvoie le nombre total de cases occupées par le serpent;
int serpent_taille(struct serpent * snake)
{
	int res=0;
	struct maillon_section * m;

	for(m=snake->sections->premier; m!=NULL; m=m->suivant)
	{
		res+= m->taille;
	}

	return res;
}

//Fonction qui rajoute au champ liste_mouv une bifurcation
void serpent_oblique(struct serpent * snake, int direction)
{
	if((snake->mouvements->taille==0) || (snake->mouvements->premier->direction != direction))
	{
		struct maillon_mouv * m = maillon_mouv_creer(snake->x, snake->y, direction);
		liste_mouv_ajouter_maillon_debut(snake->mouvements, m);
	}

	return;
}


//Fonction qui renvoie la couleur de la n-eme case du serpent en partant de la tête
int serpent_couleur_case_n(struct serpent * snake, int n)
{
	n++;
	if(n>serpent_taille(snake)) return 0; //Cas ou le serpent n'a pas n cases

	struct maillon_section * m = snake->sections->premier;
	int pos = m->taille;

	while(pos<n)
	{
		m=m->suivant;
		pos+=m->taille;
	}

	return m->couleur;
}