#ifndef _LISTE_SECTION_H
#define _LISTE_SECTION_H

struct maillon {
	int taille;
	int couleur; //entier compris entre 41 et 47 correspondant à une couleur de fond
	struct maillon *suivant; //adresse du maillon suivant
};

struct liste {
	struct maillon *premier; //adresse du premier maillon de la liste chaînée
	struct maillon *dernier; //adresse du premier maillon de la liste chaînée
	int taille; // taille de la liste; son nombre de maillons
};

/* allocation sur le tas pour un maillon de valeur v */
/* et renvoi de l'adresse du maillon */
struct maillon *maillon_creer (int taille, int couleur);

/* libération de l'espace mémoire occupé par le maillon */
void maillon_detruire (struct maillon **m);

/* allocation sur le tas pour une liste vide */
/* et renvoi de l'adresse de la liste */
struct liste *liste_creer();

/* test de la vacuité de la liste d'adresse l */
int liste_est_vide(const struct liste *l);

/* renvoi du nombre de maillons dans la liste */
int liste_longueur(const struct liste *l);

/* affichage des valeurs de la liste d'adresse l */
void liste_afficher(const struct liste *l);

/* insertion du maillon d'adresse m au début de la liste d'adresse l */
void liste_ajouter_maillon_debut(struct liste *l, struct maillon *m);

/* insertion d'un maillon d'adresse m à la fin de la liste d'adresse l */
void liste_ajouter_maillon_fin(struct liste *l, struct maillon *m);

/* extraction du premier maillon de la liste d'adresse l */
/* et renvoi de l'adresse du maillon extrait */
struct maillon *liste_extraire_maillon_debut(struct liste *l);

/* extraction du dernier maillon de la liste d'adresse l */
/* et renvoi de l'adresse du maillon extrait */
struct maillon *liste_extraire_maillon_fin(struct liste *l);

/* libération de l'espace occupé par la liste et tous ses maillons */
void liste_detruire(struct liste **l);



#endif
