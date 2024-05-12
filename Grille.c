#include "Grille.h"


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


//Prend en entrée deux entiers n et m ; retourne un pointeur sur une Grille possédant un tableau n*m alloué
struct Grille * Grille_allouer(int n, int m)
{
	struct Grille * res=malloc(sizeof(struct Grille));
	res->n=n;
	res->m=m;
	
	res->tab = malloc(sizeof(char **)*n);
	for(int i=0; i<n; i++)
	{
		res->tab[i]=malloc(sizeof(char *)*m);
		for (int j=0; j<m; j++)
		{
			res->tab[i][j]=malloc(sizeof(char)*8);			
		}
	}
	
	res->x=-1;
	res->y=-1;
	
	return res;
}



//Fonction mettant deux espaces de fond noir dans les cases du tableau de la Grille en paramètre
void Grille_vider(struct Grille * G)
{
	for(int i=0; i < G->n ; i++)
	{
		for(int j=0; j < G->m ; j++)
		{
			strcpy(G->tab[i][j], "\33[00m  \0");
		}
	}

	return ;
}


//Fonction tirant au sort une case et stocke ses coordonnées
void Grille_tirage_fruit(struct Grille * G)
{
	G->x=rand()%(G->n); //x prend une valeur entiere entre 0 et n-1
	G->y=rand()%(G->m); //y prend une valeur entiere entre 0 et m-1
}


//Fonction qui remplit la case du tableau de deux espaces de fond rouge
void Grille_remplir(struct Grille * G)
{
	if(G->x>=0 && G->y>=0)	//On verifie que x et y n'ont pas leur valeur par défaut
	{
		strcpy(G->tab[G->x][G->y], "\33[41m  \0");
	}
}

//Fonction qui désalloue la structure et son contenu
void Grille_desallouer(struct Grille ** G)
{
	for(int i=0; i<(*G)->n ; i++)
	{
		for(int j=0; j<(*G)->m ; j++)
		{
			free((*G)->tab[i][j]);
		}
		free((*G)->tab[i]);
	}
	free((*G)->tab);
	
	*G=NULL;
	
	return ;
}

//Fonction affichant la grille entourée par un liseret de couleur
void Grille_redessiner(struct Grille * G)
{

	for (int i=-1;i<=(G->n);++i)
	{
		printf("\33[45m  \33[0m");
		for(int j=0;j<G->m;++j)
		{
			if(i==-1 || i==(G->n)) { printf("\33[45m  \33[0m"); }
			else { printf("%s", G->tab[i][j]); }
			
		}
		printf("\33[45m  \33[0m");
		printf("\33[E");
	}
	
}



//Fonction qui remplit la grille renseignée avec un serpent
void Grille_remplir_serpent(struct Grille * G, struct serpent * snake)
{
	struct maillon_section * m;

	if( (snake->x>= 0) && (snake->x < G->n) && (snake->y >= 0) && (snake->y < G->m) )
	{
		if((snake->x == G->x) && (snake->y == G->y))
		{
			//On change la position du fruit
			Grille_tirage_fruit(G);
			//On fait grandir le serpent
			serpent_manger_fruit(snake);	
		}	


		sprintf(G->tab[snake->x][snake->y], "\33[%dm  ", snake->sections->premier->couleur);

		//AFFICHAGE TEMPORAIRE DES SECTIONS
		int i,j=0;
		for(m=snake->sections->premier->suivant; m!=NULL; m=m->suivant)
		{
			
			for(i=0;i<m->taille;++i)
			{
				sprintf(G->tab[snake->x][snake->y +j +1], "\33[%dm  ", m->couleur);
				j++;
			}
		}

	}

	return;
}