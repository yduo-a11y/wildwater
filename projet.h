#ifndef PROJET_H
#define PROJET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct usine {
    char *id_usine;
    float capacite_max;
    float src_total;
    float real_total;
} Usine;

typedef struct AVLusine {
    Usine *u;
    struct AVLusine *fg;
    struct AVLusine *fd;
    int eq;
} AVLusine;

int min(int a, int b);
int max(int a, int b);
int min3(int a, int b, int c);
int max3(int a, int b, int c);
AVLusine* rotationDroiteUsine(AVLusine *a);
AVLusine* rotationGaucheUsine(AVLusine *a);
AVLusine* doubleRotationDroiteUsine(AVLusine *a);
AVLusine* doubleRotationGaucheUsine(AVLusine *a);
AVLusine* equilibrerUsine(AVLusine *a);
AVLusine* insererUsine(AVLusine *a, Usine *u);
AVLusine* rechercherUsine(AVLusine *a, const char *id);
AVLusine* lireFichierSRC(const char *nom, AVLusine *arbreUsine);
AVLusine* lireFichierReal(const char *nom, AVLusine *arbreUsine);
AVLusine* lireFichierMax(const char *nom, AVLusine *arbre);

float calculerVolumeReel(float capte, float fuite);

void afficherSRC(AVLusine *a);
void afficherMAX(AVLusine *a);
void afficherREAL(AVLusine *a);
void libererAVL(AVLusine *a);

#endif
