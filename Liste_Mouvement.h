#ifndef _LISTE_MOUV_H
#define _LISTE_MOUV_H

enum dir {HAUT, BAS, GAUCHE, DROITE};
//création d'un type enum dir. HAUT vaudra 0, BAS 1, GAUCHE 3 et DROITE 4.

struct maillon_mouv
{
	//Coordonnées de la case concernée
	int x;
	int y;

	//Direction dans laquelle le serpent a obliqué
	enum dir direction;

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
void liste_mouv_ajouter_maillon_debut(struct liste_mouv *l, struct maillon_mouv *m);

//Extraction du dernier maillon de la liste d'adresse l et renvoi de son adresse
struct maillon_mouv *liste_mouv_extraire_maillon_fin(struct liste_mouv *l);

//Libération de l'espace occupé par la liste l et ses maillons
void liste_mouv_detruire(struct liste_mouv **l);

#endif