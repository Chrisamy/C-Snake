#include "Grille.h"
#include "Serpent.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{	
	srand(time(NULL));
	
	if(argc!=3)
	{
		fprintf(stderr, "ARGUMENTS ATTENDUS: hauteur longueur\n");
		return EXIT_FAILURE;
	}
	
	int n=atoi(argv[1]);
	int m=atoi(argv[2]);

	struct Grille * G=Grille_allouer(n,m);
	Grille_vider(G);
	Grille_tirage_fruit(G);
	Grille_remplir(G);

	Grille_redessiner(G);

	
	struct liste_s * liste=liste_creer;
	struct serpent * snake = serpent_creer(0,0,liste);
	
	struct maillon * m1 = maillon_creer(1, 41);
	struct maillon * m2 = maillon_creer(2, 45);
	struct maillon * m3 = maillon_creer(3, 47);

	liste_ajouter_maillon_debut(liste, m2);
	liste_ajouter_maillon_debut(liste, m1);
	liste_ajouter_maillon_fin(liste, m3);
	
	return EXIT_SUCCESS;
	
}
