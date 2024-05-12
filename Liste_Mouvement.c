#include <stdlib.h>
#include <stdio.h>
#include "Liste_Mouvement.h"


//Allocation sur le tas pour un maillon de coordonnées et direction données
struct maillon_mouv * maillon_mouv_creer(int x, int y, int direction)
{
	struct maillon_mouv * res=malloc(sizeof(struct maillon_mouv));
	
	res->x=x;
	res->y=y;
	res->direction=direction;
	res->suivant = NULL;

	return res;
}

//Destruction d'un maillon
void maillon_mouv_detruire(struct maillon_mouv **m)
{
	if (*m!= NULL) 
	{
		free(*m);
    	*m = NULL;
  }
}

//Allocation sur le tas d'une liste vide
struct liste_mouv * liste_mouv_creer()
{
	struct liste_mouv *l = malloc(sizeof(struct liste_mouv));
 	
	l->premier = NULL;
 	l->dernier = NULL;
 	l->taille = 0;
  	
 	return l;
}

//Test de vacuité
int liste_mouv_est_vide(const struct liste_mouv *l)
{
	return (l->premier==NULL);
}

//Insertion du maillon d'adresse m à la fin de la liste d'adresse l
void liste_mouv_ajouter_maillon_fin(struct liste_mouv *l, struct maillon_mouv *m)
{
  	m->suivant = NULL;
  	
  	if (liste_mouv_est_vide(l)) 
  	{
    		l->premier = m;
  	}
  	else {
  		l->dernier->suivant = m;
  	}
  	l->dernier = m;
  	++l->taille;
}

//Extraction du premier maillon de la liste d'adresse l et renvoi de son adresse
struct maillon_mouv * liste_mouv_extraire_maillon_debut(struct liste_mouv *l)
{
	struct maillon_mouv * m = l->premier;
	if(m!=NULL)
	{
		l->premier=m->suivant;
		--l->taille;
		if(liste_mouv_est_vide(l))
		{
			l->dernier=NULL;
		}

		m->suivant=NULL;
	}

	return  m;
}

//Libération de l'espace occupé par la liste l et ses maillons
void liste_mouv_detruire(struct liste_mouv **l)
{
	if(*l != NULL)
	{
		while(!liste_mouv_est_vide(*l))
		{
			struct maillon_mouv * m = liste_mouv_extraire_maillon_debut(*l);
			maillon_mouv_detruire(&m);
		}
		free(*l);
		*l = NULL;
	}
}