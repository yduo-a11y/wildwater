#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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


AVLusine* rotationDroiteUsine(AVLusine *a) {
    AVLusine *pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;
    a->eq++;
    pivot->eq = pivot->eq + 1 + (a->eq > 0 ? a->eq : 0);
    return pivot;
}

AVLusine* rotationGaucheUsine(AVLusine *a) {
    AVLusine *pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;
    a->eq--;
    pivot->eq = pivot->eq - 1 - (a->eq < 0 ? a->eq : 0);
    return pivot;
}

AVLusine* doubleRotationDroiteUsine(AVLusine *a) {
    a->fg = rotationGaucheUsine(a->fg);
    return rotationDroiteUsine(a);
}
AVLusine* doubleRotationGaucheUsine(AVLusine *a) {
    a->fd = rotationDroiteUsine(a->fd);
    return rotationGaucheUsine(a);
}

AVLusine* equilibrerUsine(AVLusine *a) {
    if(a->eq == 2){
        if(a->fd->eq >= 0){
            a= rotationGaucheUsine(a);
        } 
        else {
            a= doubleRotationGaucheUsine(a);
        }
    }
    else if (a->eq == -2) {
        if (a->fg->eq <= 0) {
            a = rotationDroiteUsine(a);
        } 
        else {
            a = doubleRotationDroiteUsine(a);
        }
    }
    return a;
}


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

//lecture du fichier usine et construction de l'AVL

AVLusine* lireFichierUsine(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier usine");
        return arbre;
    }

    char ligne[100];
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        int volume;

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

//lecture des fichiers sources et calcul du volume reel

float calculerVolumeReel(int capte,float fuite) {
    return capte * (1 - fuite/100);
}

AVLusine* lireFichierSources(const char *nom, AVLusine *arbreUsine) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier sources");
        return arbreUsine;
    }

    char ligne[100];
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        int capte;
        float fuite;
        // format : id usine;capa traitement;fuite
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

//Affichage de SRC, MAX et REAL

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

int main() {
    AVLusine *Usinetraitementmax = NULL;

    Usinetraitementmax = lireFichierUsine("usine.txt", Usinetraitementmax);
    Usinetraitementmax = lireFichierSources("source.txt", Usinetraitementmax);

    printf("\nvolume total capté par chaque usine:(SRC)\n");
    afficherSRC(Usinetraitementmax);

    printf("\nListe des usines dans l'AVL:(MAX)\n");
    afficherMAX(Usinetraitementmax);

    printf("\nvolume reellement traité par chaque usine:(REAL)\n");
    afficherREAL(Usinetraitementmax);

    return 0;
}
