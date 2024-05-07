#ifndef _LISTE_SECTION_H
#define _LISTE_SECTION_H

struct maillon_s {
	int taille;
	int couleur; //entier compris entre 41 et 47 correspondant à une couleur de fond
	struct maillon_s *suivant; //adresse du maillon suivant
};

struct liste_s {
	struct maillon_s *premier; //adresse du premier maillon de la liste chaînée
	struct maillon_s *dernier; //adresse du premier maillon de la liste chaînée
	int taille; // taille de la liste; son nombre de maillons
};

/* allocation sur le tas pour un maillon de valeur v */
/* et renvoi de l'adresse du maillon */
struct maillon_s *maillon_creer (int taille, int couleur);

/* libération de l'espace mémoire occupé par le maillon */
void maillon_detruire (struct maillon_s **m);

/* allocation sur le tas pour une liste vide */
/* et renvoi de l'adresse de la liste */
struct liste_s *liste_creer();

/* test de la vacuité de la liste d'adresse l */
int liste_est_vide(const struct liste_s *l);

/* renvoi du nombre de maillons dans la liste */
int liste_longueur(const struct liste_s *l);

/* affichage des valeurs de la liste d'adresse l */
void liste_afficher(const struct liste_s *l);

/* insertion du maillon d'adresse m au début de la liste d'adresse l */
void liste_ajouter_maillon_debut(struct liste_s *l, struct maillon_s *m);

/* insertion d'un maillon d'adresse m à la fin de la liste d'adresse l */
void liste_ajouter_maillon_fin(struct liste_s *l, struct maillon_s *m);

/* extraction du premier maillon de la liste d'adresse l */
/* et renvoi de l'adresse du maillon extrait */
struct maillon_s *liste_extraire_maillon_debut(struct liste_s *l);

/* extraction du dernier maillon de la liste d'adresse l */
/* et renvoi de l'adresse du maillon extrait */
struct maillon_s *liste_extraire_maillon_fin(struct liste_s *l);

/* libération de l'espace occupé par la liste et tous ses maillons */
void liste_detruire(struct liste_s **l);



#endif
