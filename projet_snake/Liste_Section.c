#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "Liste_Section.h"

/* Alloue sur le tas de la mémoire pour un maillon de couleur renseignée */
/* et renvoie l'adresse du maillon */
struct maillon_s *maillon_creer (int taille, int couleur) 
{
	struct maillon_s * res=malloc(sizeof(struct maillon_s));
	res=NULL;
	if(couleur>=41 || couleur<=47)
	{
		res->taille=taille;
		res->couleur=couleur;
		res->suivant = NULL;
	}	
	return res;
}

/* Libère l'espace mémoire occupé sur le tas par le maillon d'adresse m */
void maillon_detruire (struct maillon_s **m) 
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
struct liste_s *liste_creer() 
{
 	struct liste_s *l = malloc(sizeof(struct liste_s));
 	
 	l->premier = NULL;
  	l->dernier = NULL;
  	l->taille = 0;
  	
  	return l;
}

/** Teste si la liste est vide */
/* renvoie un entier ≠ 0 si la liste d'adresse l est vide, 0 sinon */
int liste_est_vide(const struct liste_s *l) 
{
  	return (l->premier == NULL);
}

/** Renvoie le nombre de maillons dans la liste d'adresse l */
int liste_longueur(const struct liste_s *l) 
{
  	return l->taille;
}

/* Affiche les valeurs de la liste d'adresse l */
void liste_afficher(const struct liste_s *l) 
{
  struct maillon_s *m;
  
  for (m = l->premier; m != NULL; m = m->suivant) 
  {
     	printf("%d ", m->couleur);
  }
  
  	printf("\n");
}

/* Insère le maillon d'adresse m au début de la liste d'adresse l */
void liste_ajouter_maillon_debut(struct liste_s *l, struct maillon_s *m) 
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
void liste_ajouter_maillon_fin(struct liste_s *l, struct maillon_s *m) 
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
struct maillon_s *liste_extraire_maillon_debut(struct liste_s *l) 
{
  	struct maillon_s *m = l->premier;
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
struct maillon_s *liste_extraire_maillon_fin(struct liste_s *l) 
{
  	struct maillon_s *m = l->premier, *res;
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
void liste_detruire(struct liste_s **l) 
{
  	if (*l != NULL) 
  	{
    		while (!liste_est_vide(*l)) 
    	{
      		struct maillon_s *m = liste_extraire_maillon_debut(*l);
      		maillon_detruire(&m);
    	}
    		free(*l);
    		*l = NULL;
  }
}





