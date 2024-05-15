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
		Grille_remplir(G);

		if(!game_over)
		{

			//On regarde la touche appuyée pour savoir dans quelle direction aller
			switch(ch_dern) //les seules touches prises en compte sont les fleches directionnelles
			{
				case KEY_UP:
					serpent_oblique(snake, HAUT);
					snake->x --; //on fait "monter" la tete du serpent
					break;

				case KEY_DOWN:
					serpent_oblique(snake, BAS);
					snake->x ++; //on fait "descendre" la tete du serpent
					break;

				case KEY_LEFT:
					serpent_oblique(snake, GAUCHE);
					snake->y --; //on "decale vers la gauche" la tete du serpent
					break;

				case KEY_RIGHT:
					serpent_oblique(snake, DROITE);
					snake->y ++; //on "decale vers la droite" la tete du serpent
					break;
			}
			
			if(!Jeu1_afficher_serpent(G,snake))
			{
				game_over=1;
			}  


			if(!game_over) Grille_redessiner(G); // On redessine la grille après modifications

	    	printf("\33[1E(Appuyez sur ECHAP pour quitter)\33[1E");
	    	printf("SCORE ACTUEL: %d\33[1E", G->score);
		}
		
		else
		{
			Grille_redessiner(G);
			printf("Partie terminée!\33[1E");
			printf("(Appuyez sur ECHAP pour quitter)\33[1E");
			printf("SCORE FINAL : %d\33[1E", G->score);
	    	
		}

		fflush(stdout); 

	} while(ch!=27);


	endwin(); //Remet le terminal en état

	return;
}

//Fonction qui remplit la grille renseignée avec un serpent
//Renvoie 0 si le serpent s'est heurté à lui-même, 1 sinon
//Prend en compte les collisions avec le bord
int Jeu1_afficher_serpent(struct Grille * G, struct serpent * snake)
{
	int i;
	int x_cible=snake->x;
	int y_cible=snake->y;

	struct maillon_mouv * m;

	if( (snake->x>= 0) && (snake->x < G->n) && (snake->y >= 0) && (snake->y < G->m) )
	{

		//Test: le serpent est-il sur le fruit?
		if((snake->x == G->x) && (snake->y == G->y))
		{
			//On incrémente le score
			G->score++;
			//On change la position du fruit
			Grille_tirage_fruit(G);
			//On fait grandir le serpent
			serpent_manger_fruit(snake);
		}	



		sprintf(G->tab[snake->x][snake->y], "\33[%dm  ", serpent_couleur_case_n(snake, 0));

		if((snake->sections->taille>1)) //si le serpent n'est pas réduit à sa tête
		{
			m = snake->mouvements->premier;

			for(i=1 ; i<serpent_taille(snake) ; i++) //Pour chaque case du snake hormis la tête
			{

				

				switch(m->direction) //On s'interesse au mouvement le + recent
				{
					case HAUT:
						x_cible ++;
						break;
					
					case BAS:
						x_cible --;
						break;

					case GAUCHE:
						y_cible ++;
						break;

					case DROITE:
						y_cible--;
						break;

				}


				//Test 1:	le fruit est il sous une case autre que la tête?
				if((x_cible==G->x) && (y_cible==G->y)) Grille_tirage_fruit(G);


				//Test 2:	Est-on a la case de la bifurcation ?
				if(((x_cible == m->x) && (y_cible == m->y)) && (snake->mouvements->taille!=1))
				{
					m = m->suivant;
				}
				
				//Test 3:	Le serpent s'est-il heurté à lui-même?
				if((x_cible == snake->x) && (y_cible == snake->y))
				{
					return 0;
				}

				sprintf(G->tab[x_cible][y_cible], "\33[%dm  ", serpent_couleur_case_n(snake, i));

			}

			while(m->suivant!=NULL)
			{
				struct maillon_mouv * tmp = liste_mouv_extraire_maillon_fin(snake->mouvements);
				maillon_mouv_detruire(&tmp);
			}
			
		}
	
	}
		

		

	return 1;
}
