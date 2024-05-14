#ifndef _GRILLE_H
#define _GRILLE_H
#include "Serpent.h"

struct Grille{
	int n; //hauteur
	int m; //longueur
	
	char *** tab;
	 
	int x;
	int y; //coordonnées de la case contenant le fruit

	int score;
};

//Prend en entrée deux entiers n et m ; retourne un pointeur sur une Grille possédant un tableau n*m alloué
struct Grille * Grille_allouer(int n, int m);

//Fonction mettant deux espaces de fond noir dans les cases du tableau de la Grille en paramètre
void Grille_vider(struct Grille * G);

//Fonction tirant au sort une case et stocke ses coordonnées
void Grille_tirage_fruit(struct Grille * G);

//Fonction qui remplit la case du tableau de deux espaces de fond rouge
void Grille_remplir(struct Grille * G);

//Fonction qui désalloue la structure et son contenu
void Grille_desallouer(struct Grille ** G);

//Fonction affichant la grille entourée par un liseret de couleur
void Grille_redessiner(struct Grille * G);

//Fonction qui remplit la grille renseignée avec un serpent
//Renvoie 0 si le serpent s'est heurté à lui-même, 1 sinon
int Grille_remplir_serpent(struct Grille * G, struct serpent * snake);

#endif
