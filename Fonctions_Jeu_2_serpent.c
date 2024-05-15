#include "Fonctions_Jeu.h"
#include <ncurses.h>

void jeu_2_serpent(int delai, struct Grille * G, struct serpent * snake)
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

		if(ch!=-1)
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
			
			if(!Jeu2_afficher_serpent(G,snake))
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

printf("DEBUG: G->n = %d        G->m = %d\33[1E", G->n, G->m);	
	    	printf("snake->x = %d snake->y = %d\33[1E", snake->x, snake->y);
	    	printf("taille du snake: %d\33[1E", serpent_taille(snake) );	


	    	struct maillon_mouv * m;
	    	for(m=snake->mouvements->premier;m!=NULL; m=m->suivant)
	    	{
	    		printf("( %2d , %2d) : %d \33[1E", m->x, m->y, m->direction);
	    	}

		fflush(stdout); 

	} while(ch!=27);


	endwin(); //Remet le terminal en état

	return;
}

//Fonction qui remplit la grille renseignée avec un serpent
//Renvoie 0 si le serpent s'est heurté à lui-même, 1 sinon
//Le serpent réapparait du côté opposé s'il se heurte à un bord
int Jeu2_afficher_serpent(struct Grille * G, struct serpent * snake)
{
	int i;
	int x_cible=snake->x;
	int y_cible=snake->y;
	int x_max=G->n; //indice maximal possible pour x dans la grille + 1
	int y_max=G->m; //indice maximal possible pour y dans la grille + 1

	struct maillon_mouv * m;

	//Test: le serpent a-t-il des coordonnées négatives ?
	if(snake->x<0) snake->x = x_max - 1;
	if(snake->y<0) snake->y = y_max - 1;

	//Test: le serpent dépasse t-il les bordures inférieure et droite?
	if(snake->x==x_max) snake->x = 0;
	if(snake->y==y_max) snake->y = 0;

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


			//Test 1:	la case ciblée a t-elle des coordonnées négatives ?
			if(x_cible<0) x_cible = x_max - 1;
			if(y_cible<0) y_cible= y_max - 1;

			//Test 2:	la case ciblée dépasse t-elle les bordures inférieure et droite?
			if(x_cible==x_max) x_cible = 0;
			if(y_cible==y_max) y_cible = 0;

			//Test 3:	le fruit est il sous une case autre que la tête?
			if((x_cible==G->x) && (y_cible==G->y)) Grille_tirage_fruit(G);


			//Test 4:	Est-on a la case de la bifurcation ?
			if(((x_cible == m->x) && (y_cible == m->y)) && (snake->mouvements->taille!=1))
			{
				m = m->suivant;
			}
				
			//Test 5:	Le serpent s'est-il heurté à lui-même?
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
	
	return 1;
}

