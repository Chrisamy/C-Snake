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
void liste_mouv_ajouter_maillon_debut(struct liste_mouv *l, struct maillon_mouv *m)
{
	if(liste_mouv_est_vide(l))
	{
		l->dernier = m;
	}
	m->suivant=l->premier;
  	l->premier = m;
  	++l->taille;
}

//Extraction du dernier maillon de la liste d'adresse l et renvoi de son adresse
struct maillon_mouv *liste_mouv_extraire_maillon_fin(struct liste_mouv *l) 
{
  	struct maillon_mouv *m = l->premier, *res;
  	if (m == NULL) 
  	{
  	  	return m; 
  	}	
  	
  	--l->taille;
  	
  	if (m->suivant == NULL) 
  	{
    		l->premier = NULL;
    		l->dernier = NULL;
    		return m;
  	}
  	
  	while (m->suivant->suivant != NULL) 
  	{
    		m = m->suivant;
  	}
  	
  	l->dernier = m;
  	res = m->suivant;
  	m->suivant = NULL;
  		
  	return res;
}

//Libération de l'espace occupé par la liste l et ses maillons
void liste_mouv_detruire(struct liste_mouv **l)
{
	if(*l != NULL)
	{
		while(!liste_mouv_est_vide(*l))
		{
			struct maillon_mouv * m = liste_mouv_extraire_maillon_fin(*l);
			maillon_mouv_detruire(&m);
		}
		free(*l);
		*l = NULL;
	}
}