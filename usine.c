#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"
#include "usine.h"

AVLusine* insererUsine(AVLusine *a, Usine *u) {
    if (a == NULL) {
        AVLusine *n = malloc(sizeof(AVLusine));
        if(n==NULL){
            exit(EXIT_FAILURE);
        }
        n->u = u;
        n->fg = n->fd = NULL;
        n->eq = 0;
        return n;
    }

    int cmp = strcmp(u->id_usine, a->u->id_usine);

    if (cmp == 0) {  // fusion
        a->u->capacite_max += u->capacite_max;
        return a;
    }

    if (cmp < 0) {
        a->fg = insererUsine(a->fg, u);
        a->eq--;
    } else {
        a->fd = insererUsine(a->fd, u);
        a->eq++;
    }
    return equilibrerUsine(a);
}

AVLusine* rechercherUsine(AVLusine *a, const char *id) {
    if (a== NULL){
        return NULL;
    }
    int cmp = strcmp(id, a->u->id_usine);
    if (cmp == 0){
        return a;
    }
    else if (cmp < 0){
        return rechercherUsine(a->fg, id);
    }
    else{
    return rechercherUsine(a->fd, id);
}
}
AVLusine* lireFichierUsine(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier usine");
        return arbre;
    }

    char ligne[100], idusine[50];
    int volume;

    while (fgets(ligne, sizeof(ligne), f)) {
        if (sscanf(ligne, "%49[^;];%d", idusine, &volume) == 2) {

            Usine *u = malloc(sizeof(Usine));
            u->id_usine = strdup(idusine);
            u->capacite_max = volume;
            u->src_total = 0;
            u->real_total = 0;

            arbre = insererUsine(arbre, u);
        }
    }
    fclose(f);
    return arbre;
}

float calculerVolumeReel(int capte, float fuite) {
    return capte * (1 - fuite / 100.0);
}

AVLusine* lireFichierSources(const char *nom, AVLusine *arbreUsine) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier sources");
        return arbreUsine;
    }

    char ligne[100], idusine[50];
    int capte;
    float fuite;

    while (fgets(ligne, sizeof(ligne), f)) {
        if (sscanf(ligne, "%49[^;];%d;%f", idusine, &capte, &fuite) == 3) {
            AVLusine *u = rechercherUsine(arbreUsine, idusine);
            if (u) {
                u->u->src_total += capte;
                u->u->real_total += calculerVolumeReel(capte, fuite);
            }
        }
    }
    fclose(f);
    return arbreUsine;
}

void afficherSRC(AVLusine *a) {
    if (a== NULL){
        return ;
    }
    afficherSRC(a->fg);
    printf("Usine ID: %s, Volume total capté par les sources: %d million de m3\n", a->u->id_usine, a->u->src_total);
    afficherSRC(a->fd);
}

void afficherMAX(AVLusine *a) {
    if (a== NULL){
        return ;
    }
    afficherMAX(a->fg);
    printf("Usine ID: %s, Capacité max: %d\n", a->u->id_usine, a->u->capacite_max);
    afficherMAX(a->fd);
}

void afficherREAL(AVLusine *a) {
    if (a== NULL){
        return;
    }
    afficherREAL(a->fg);
    printf("Usine ID: %s, Volume réellement traité: %.2f million de m3\n", a->u->id_usine, a->u->real_total);
    afficherREAL(a->fd);
}

void libererAVL(AVLusine *a) {
    if (!a) return;

    libererAVL(a->fg);
    libererAVL(a->fd);

    if (a->u) {
        free(a->u->id_usine);  // libère la chaîne
        free(a->u);            // libère la structure Usine
    }

    free(a); // libère le nœud AVL
}
