#ifndef _LISTE_SECTION_H
#define _LISTE_SECTION_H

struct maillon_section {
	int taille;
	int couleur; //entier compris entre 41 et 47 correspondant à une couleur de fond
	struct maillon_section *suivant; //adresse du maillon suivant
};

struct liste_section {
	struct maillon_section *premier; //adresse du premier maillon de la liste chaînée
	struct maillon_section *dernier; //adresse du premier maillon de la liste chaînée
	int taille; // taille de la liste; son nombre de maillons
};

/* allocation sur le tas pour un maillon de valeur v */
/* et renvoi de l'adresse du maillon */
struct maillon_section *maillon_section_creer (int taille, int couleur);

/* libération de l'espace mémoire occupé par le maillon */
void maillon_section_detruire (struct maillon_section **m);

/* allocation sur le tas pour une liste vide */
/* et renvoi de l'adresse de la liste */
struct liste_section *liste_section_creer();

/* test de la vacuité de la liste d'adresse l */
int liste_section_est_vide(const struct liste_section *l);

/* affichage des valeurs de la liste d'adresse l */
void liste_section_afficher(const struct liste_section *l);

/* insertion du maillon d'adresse m au début de la liste d'adresse l */
void liste_section_ajouter_maillon_debut(struct liste_section *l, struct maillon_section *m);

/* insertion d'un maillon d'adresse m à la fin de la liste d'adresse l */
void liste_section_ajouter_maillon_fin(struct liste_section *l, struct maillon_section *m);

/* extraction du premier maillon de la liste d'adresse l */
/* et renvoi de l'adresse du maillon extrait */
struct maillon_section *liste__section_extraire_maillon_debut(struct liste_section *l);

/* extraction du dernier maillon de la liste d'adresse l */
/* et renvoi de l'adresse du maillon extrait */
struct maillon_section *liste__section_extraire_maillon_fin(struct liste_section *l);

/* libération de l'espace occupé par la liste et tous ses maillons */
void liste_section_detruire(struct liste_section **l);



#endif
