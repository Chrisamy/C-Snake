all: Grille.o Liste_Section.o Serpent.o main.o
	gcc Grille.o main.o -o Projet

Grille.o: Grille.h Grille.c
	gcc -c -Wall -std=c99 Grille.c
	
Liste_Section.o: Liste_Section.h Liste_Section.c
	gcc -c -Wall -std=c99 Liste_Section.c

Serpent.o: Serpent.h Serpent.c
	gcc -c -Wall -std=c99 Serpent.c
	
main.o: main.c Grille.h Serpent.h
	gcc -c -Wall -std=c99 main.c
	
clear:
	rm -i *.o
