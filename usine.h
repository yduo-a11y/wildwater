#ifndef USINE_H
#define USINE_H

typedef struct usine {
    char *id_usine;
    int capacite_max;
    int src_total;
    float real_total;
} Usine;

typedef struct AVLusine {
    Usine *u;
    struct AVLusine *fg;
    struct AVLusine *fd;
    int eq;
} AVLusine;

AVLusine* insererUsine(AVLusine *a, Usine *u);
AVLusine* rechercherUsine(AVLusine *a, const char *id);
AVLusine* lireFichierUsine(const char *nom, AVLusine *arbre);
AVLusine* lireFichierSources(const char *nom, AVLusine *arbreUsine);

float calculerVolumeReel(int capte, float fuite);

void afficherSRC(AVLusine *a);
void afficherMAX(AVLusine *a);
void afficherREAL(AVLusine *a);
void libererAVL(AVLusine *a);

#endif
