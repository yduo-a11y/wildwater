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

int calcul_source(FILE *f,float *volume_reel);
Reseaux* creation_chainon(float a,const char* id);
Avl* creer_noeud_avl(const char* id, Reseaux* r);
Avl* equilibrerAVL(Avl* a);
Avl* rotationGauche(Avl* a);
Avl* rotationDroite(Avl* a);
int min(int a, int b);
int max(int a, int b);
int min3(int a, int b, int c);
int max3(int a, int b, int c);
Avl* doubleRotationGauche(Avl* a);
Avl* doubleRotationDroite(Avl* a);
Avl* insererAvl(Avl* a, Avl* nouveau, int *hauteur);
Reseaux* recherche_amont_avl(Avl* a, const char* id);
void insertion_chainon(Reseaux* chainon_amont,Reseaux* nvjonction);
void free_Avl_et_chainon(Avl* a);
float calcul_leak_usine(Reseaux* a);




void parcoursInfixe(Avl* a);



