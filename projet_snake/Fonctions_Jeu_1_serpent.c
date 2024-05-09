#include "Fonctions_Jeu.h"
#include <ncurses.h>

void jeu_1_serpent(int delai, struct Grille * G, struct serpent * snake)
{
	int ch, ch_dern;
	int game_over=0;

	//INITIALISATION DE NCURSES
	initscr();
	raw();
	keypad(stdscr, TRUE);
	noecho(); //fait en sorte que les caracteres entrées ne soient pas renvoyés par echo

	halfdelay(delai); //force getch à s'interrompre au bout du nombre de dixieme de secondes spécifié
	
	//Boucle do/while qui ne s'arrete que quand la touche Echap est appuyée
	do{

		ch=getch();

		if(ch==-1)
		{
			//Si la tête du snake a heurté un bord
			if( (snake->x< 0) || (snake->x >= G->n) || (snake->y < 0) || (snake->y >= G->m) )
			{
				game_over=1;
			}
		}

		else
		{
			ch_dern=ch; //on sauvegarde la derniere touche appuyée
		}



		printf("\33[2J"); // Efface l'écran à chaque boucle pour simuler le mouvement
    	printf("\33[H");  // Replace le curseur en haut à gauche
		Grille_vider(G); // efface le serpent

		if(!game_over)
		{

			//On regarde la touche appuyée pour savoir dans quelle direction aller
			switch(ch_dern) //les seules touches prises en compte sont les fleches directionnelles
			{
				case KEY_UP:
					snake->x --; //on fait "monter" la tete du serpent
					break;
				case KEY_DOWN:
					snake->x ++; //on fait "descendre" la tete du serpent
					break;
				case KEY_LEFT:
					snake->y --; //on "decale vers la gauche" la tete du serpent
					break;
				case KEY_RIGHT:
					snake->y ++; //on "decale vers la droite" la tete du serpent
					break;
			}
			
			Grille_remplir_serpent(G,snake); 
		}
		
		Grille_redessiner(G); // On redessine la grille après modifications

    	printf("(Appuyez sur ECHAP pour quitter)\33[1E");
    	printf("DEBUG: G->n = %d        G->m = %d ", G->n, G->m);	
    	printf("   snake->x = %d    snake->y = %d ", snake->x, snake->y);	

		fflush(stdout); 

	} while(ch!=27);


	endwin(); //Remet le terminal en état

	return;
}