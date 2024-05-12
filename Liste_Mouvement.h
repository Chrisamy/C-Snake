#ifndef _LISTE_MOUV_H
#define _LISTE_MOUV_H

#define HAUT 1
#define BAS 2
#define GAUCHE 3
#define DROITE 4

struct maillon_mouv
{
	//Coordonnées de la case concernée
	int x;
	int y;

	//Direction dans laquelle le serpent a obliqué
	int direction;

	struct maillon_mouv * suivant;
};

struct liste_mouv
{
	struct maillon_mouv * premier;
	struct maillon_mouv * dernier;
	int taille;
};


//Allocation sur le tas pour un maillon de coordonnées et direction données
struct maillon_mouv * maillon_mouv_creer(int x, int y, int direction);

//Destruction d'un maillon
void maillon_mouv_detruire(struct maillon_mouv **m);

//Allocation sur le tas d'une liste vide
struct liste_mouv * liste_mouv_creer();

//Test de vacuité
int liste_mouv_est_vide(const struct liste_mouv *l);

//Insertion du maillon d'adresse m à la fin de la liste d'adresse l
void liste_mouv_ajouter_maillon_fin(struct liste_mouv *l, struct maillon_mouv *m);

//Extraction du premier maillon de la liste d'adresse l et renvoi de son adresse
struct maillon_mouv * liste_mouv_extraire_maillon_debut(struct liste_mouv *l);

//Libération de l'espace occupé par la liste l et ses maillons
void liste_mouv_detruire(struct liste_mouv **l);

#endif