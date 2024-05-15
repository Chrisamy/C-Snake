#ifndef _JEU_H
#define _JEU_H

#include "Grille.h"
#include "Serpent.h"

//1ER JEU: Jeu à un serpent. Défini dans le fichier Fonctions_Jeu_1_serpent.c
void jeu_1_serpent(int delai, struct Grille * G, struct serpent * snake); 
//Fonction qui remplit la grille renseignée avec un serpent
//Renvoie 0 si le serpent s'est heurté à lui-même, 1 sinon
//Prend en compte les collisions avec le bord
int Jeu1_afficher_serpent(struct Grille * G, struct serpent * snake);



//2EME JEU: Variante sans bordure. Défini dans le fichier Fonctions_Jeu_2_serpent.c
void jeu_2_serpent(int delai, struct Grille * G, struct serpent * snake);
//FONCTION UTILISEE PAR LE JEU 2
//Fonction qui remplit la grille renseignée avec un serpent
//Renvoie 0 si le serpent s'est heurté à lui-même, 1 sinon
//Le serpent réapparait du côté opposé s'il se heurte à un bord
int Jeu2_afficher_serpent(struct Grille * G, struct serpent * snake);

#endif