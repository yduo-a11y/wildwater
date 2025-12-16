#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct reseaux{
char id[25];
float pfuite;
float volume_reel;
int nbnoeux;
struct reseaux* suivant;
struct reseaux* aval;
struct reseaux* amont;
}Reseaux;

typedef struct avl{
struct avl* fd;
struct avl* fg;
char id[25];
int h;
Reseaux* adresse_chainon;
}Avl;



