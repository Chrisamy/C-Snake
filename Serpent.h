#ifndef _SERPENT_H
#define _SERPENT_H
#include "Liste_Section.h"
#include "Liste_Mouvement.h"

struct serpent{
	int x;
	int y; //coordonnées de la tête du serpent
	
	struct liste_section * sections; //liste chainée des sections qui composent le serpent
	struct liste_mouv * mouvements; //liste chainée des différentes bifurcations du serpent
};

//Fonction qui crée un serpent en renseignant les coordonnées de sa tête et l'adresse de la liste de ses sections
struct serpent * serpent_creer(int x, int y);

//Fonction qui détruit un serpent
void serpent_detruire(struct serpent ** snake); 

//Fonction qui agrandit le serpent une fois un fruit mangé de façon aléatoire
void serpent_manger_fruit(struct serpent * snake);

//Fonction qui renvoie le nombre total de cases occupées par le serpent;
int serpent_taille(struct serpent * snake);

//Fonction qui rajoute au champ liste_mouv une bifurcation
void serpent_oblique(struct serpent * snake, int direction);

//Fonction qui renvoie la couleur de la n-eme case du serpent en partant de la tête
int serpent_couleur_case_n(struct serpent * snake, int n);


#endif
