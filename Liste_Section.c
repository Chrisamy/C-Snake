#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "Liste_Section.h"

/* Alloue sur le tas de la mémoire pour un maillon de couleur renseignée */
/* et renvoie l'adresse du maillon */
struct maillon_section *maillon_section_creer (int taille, int couleur) 
{
	struct maillon_section * res=malloc(sizeof(struct maillon_section));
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
void maillon_section_detruire (struct maillon_section **m) 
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
struct liste_section *liste_section_creer() 
{
 	struct liste_section *l = malloc(sizeof(struct liste_section));
 	
 	l->premier = NULL;
  l->dernier = NULL;
  l->taille = 0;
  	
  return l;
}

/** Teste si la liste est vide */
/* renvoie un entier ≠ 0 si la liste d'adresse l est vide, 0 sinon */
int liste_section_est_vide(const struct liste_section *l) 
{
  	return (l->premier == NULL);
}

/* Affiche les valeurs de la liste d'adresse l */
void liste_section_afficher(const struct liste_section *l) 
{
  struct maillon_section *m;
  
  for (m = l->premier; m != NULL; m = m->suivant) 
  {
     	printf("%d ", m->couleur);
  }
  
  	printf("\n");
}

/* Insère le maillon d'adresse m au début de la liste d'adresse l */
void liste_section_ajouter_maillon_debut(struct liste_section *l, struct maillon_section *m) 
{
  	if (liste_section_est_vide(l)) 
  	{
  	  	l->dernier = m; 
  	}
  	m->suivant = l->premier;
  	l->premier = m;
  	++l->taille;
}


/* Insère le maillon d'adresse m à la fin de la liste d'adresse l */
void liste_section_ajouter_maillon_fin(struct liste_section *l, struct maillon_section *m) 
{
  	m->suivant = NULL;
  	
  	if (liste_section_est_vide(l)) 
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
struct maillon_section *liste_section_extraire_maillon_debut(struct liste_section *l) 
{
  struct maillon_section *m = l->premier;
  if (m != NULL) 
  {
  		l->premier = m->suivant;
    	--l->taille;
    	if (liste_section_est_vide(l)) 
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
struct maillon_section *liste_section_extraire_maillon_fin(struct liste_section *l) 
{
  	struct maillon_section *m = l->premier, *res;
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
void liste_section_detruire(struct liste_section **l) 
{
  	if (*l != NULL) 
  	{
    		while (!liste_section_est_vide(*l)) 
    	{
      		struct maillon_section *m = liste_section_extraire_maillon_debut(*l);
      		maillon_section_detruire(&m);
    	}
    	free(*l);
    	*l = NULL;
  }
}





