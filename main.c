#include "Grille.h"
#include "Serpent.h"
#include "Fonctions_Jeu.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{	
	srand(time(NULL));
	
	if(argc!=5)
	{
		fprintf(stderr, "4 ARGUMENTS ATTENDUS: hauteur, longueur, temps de délai désiré, mode de jeu\n");
		fprintf(stderr, "MODES DE JEU DISPONIBLES:\n");
		fprintf(stderr, "1 - Jeu à un serpent avec bordures\n");
		fprintf(stderr, "2 - Jeu à un serpent sans bordures\n");
		return EXIT_FAILURE;
	}
	
	int n=atoi(argv[1]);
	int m=atoi(argv[2]);
	int delai=atoi(argv[3]);
	int mode=atoi(argv[4]);

	if((mode!=1)&&(mode!=2))
	{
		perror("Mode de jeu non reconnu");
		exit(2);

	}


	//Creation de la grille et du serpent;
	struct Grille * G=Grille_allouer(n,m);	
	Grille_vider(G);
	Grille_tirage_fruit(G);
	Grille_remplir(G);
	
	struct serpent * snake = serpent_creer(G->n/2,G->m/2);

	if(mode==1)
	{
		jeu_1_serpent(delai, G, snake);
	}
	
	if(mode==2)
	{
		jeu_2_serpent(delai, G, snake);
	}

	Grille_desallouer(&G);
	serpent_detruire(&snake);
	
	return EXIT_SUCCESS;
	
}
