#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "Liste_Section.h"

/* Alloue sur le tas de la mémoire pour un maillon de couleur renseignée */
/* et renvoie l'adresse du maillon */
struct maillon *maillon_creer (int taille, int couleur) 
{
	struct maillon * res=malloc(sizeof(struct maillon));
	res->taille=taille;
	if(couleur>=41 && couleur<=47)
	{
		res->couleur=couleur;
	}	
	else
	{
		res->couleur=0;
	}
	res->suivant = NULL;
	return res;
}

/* Libère l'espace mémoire occupé sur le tas par le maillon d'adresse m */
void maillon_detruire (struct maillon **m) 
{

	
  	if (*m!= NULL) 
	{
		free(*m);
    		*m = NULL;
  	}
  	
  	
}

/* Alloue sur le tas de la mémoire pour une liste, */
/* initialise cette liste à la liste vide */
/* et renvoie l'adresse de la liste allouée */
struct liste *liste_creer() 
{
 	struct liste *l = malloc(sizeof(struct liste));
 	
 	l->premier = NULL;
  	l->dernier = NULL;
  	l->taille = 0;
  	
  	return l;
}

/** Teste si la liste est vide */
/* renvoie un entier ≠ 0 si la liste d'adresse l est vide, 0 sinon */
int liste_est_vide(const struct liste *l) 
{
  	return (l->premier == NULL);
}

/** Renvoie le nombre de maillons dans la liste d'adresse l */
int liste_longueur(const struct liste *l) 
{
  	return l->taille;
}

/* Affiche les valeurs de la liste d'adresse l */
void liste_afficher(const struct liste *l) 
{
  struct maillon *m;
  
  for (m = l->premier; m != NULL; m = m->suivant) 
  {
     	printf("%d ", m->couleur);
  }
  
  	printf("\n");
}

/* Insère le maillon d'adresse m au début de la liste d'adresse l */
void liste_ajouter_maillon_debut(struct liste *l, struct maillon *m) 
{
  	if (liste_est_vide(l)) 
  	{
  	  	l->dernier = m; 
  	}
  	m->suivant = l->premier;
  	l->premier = m;
  	++l->taille;
}


/* Insère le maillon d'adresse m à la fin de la liste d'adresse l */
void liste_ajouter_maillon_fin(struct liste *l, struct maillon *m) 
{
  	m->suivant = NULL;
  	
  	if (liste_est_vide(l)) 
  	{
    		l->premier = m;
  	}
  	else {
  		l->dernier->suivant = m;
  	}
  	l->dernier = m;
  	++l->taille;
}

/** Extrait le premier maillon de la liste d'adresse l */
/* et renvoie l'adresse du maillon extrait */
/** Renvoie NULL si la liste est vide */
struct maillon *liste_extraire_maillon_debut(struct liste *l) 
{
  	struct maillon *m = l->premier;
  	if (m != NULL) 
  	{
    		l->premier = m->suivant;
    		--l->taille;
    	if (liste_est_vide(l)) 
    	{
     		l->dernier = NULL; 
    	}
    		m->suivant = NULL;
  	}
  		return m;
	}

/** Extrait le dernier maillon de la liste d'adresse l */
/* et renvoie l'adresse du maillon extrait */
/* Renvoie NULL si la liste est vide */
struct maillon *liste_extraire_maillon_fin(struct liste *l) 
{
  	struct maillon *m = l->premier, *res;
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

/** Libère l'espace mémoire occupé sur le tas par la liste et tous ses maillons */
void liste_detruire(struct liste **l) 
{
  	if (*l != NULL) 
  	{
    		while (!liste_est_vide(*l)) 
    	{
      		struct maillon *m = liste_extraire_maillon_debut(*l);
      		maillon_detruire(&m);
    	}
    		free(*l);
    		*l = NULL;
  }
}





