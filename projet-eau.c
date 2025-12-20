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
            a->u->src_total += u->src_total;
            a->u->real_total += u->real_total;
        
            free(u->id_usine);
            free(u);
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

AVLusine* lireFichierMax(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier max");
        return arbre;
    }

    char ligne[100];
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        float volume;

        if (sscanf(ligne, "%49[^;];%f", idusine, &volume) == 2) {

            Usine *u = malloc(sizeof(Usine));
            u->id_usine = strdup(idusine);
            u->capacite_max = volume/1000;
            u->src_total = 0;
            u->real_total = 0;

            arbre = insererUsine(arbre, u);
        }
    }

    fclose(f);
    return arbre;
}

//lecture des fichiers sources et calcul du volume reel

float calculerVolumeReel(float capte,float fuite) {
    return capte=(capte * (1 - fuite/100))/1000;
}

AVLusine* lireFichierSRC(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier src");
        return arbre;
    }

    char ligne[100];
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        float capte;
        // format : id usine;capa traitement;fuite
        if (sscanf(ligne, "%49[^;];%f", idusine, &capte) == 2) {
            Usine *u = malloc(sizeof(Usine));
            u->id_usine = strdup(idusine);
            u->capacite_max = 0;
            u->src_total = capte/1000;
            u->real_total = 0;

            arbre = insererUsine(arbre, u);
        }
    }

    fclose(f);
    return arbre;
}

AVLusine* lireFichierReal(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier real");
        return arbre;
    }

    char ligne[100];
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        float capte;
        float fuite;
        // format : id usine;real
        if (sscanf(ligne, "%49[^;];%f;%f", idusine, &capte, &fuite) == 3) {
            Usine *u = malloc(sizeof(Usine));
            u->id_usine = strdup(idusine);
            u->capacite_max = 0;
            u->src_total = 0;
            u->real_total = calculerVolumeReel(capte, fuite);

            arbre = insererUsine(arbre, u);
        }
    }

    fclose(f);
    return arbre;
}

//Affichage de SRC, MAX et REAL

void afficherSRC(AVLusine *a) {
    if (a== NULL){
        return ;
    }
    afficherSRC(a->fg);
    printf("%s;%.4f\n", a->u->id_usine, a->u->src_total);
    afficherSRC(a->fd);
}

void afficherMAX(AVLusine *a) {
    if (a== NULL){
        return ;
    }
    afficherMAX(a->fg);
    printf("%s;%.4f\n", a->u->id_usine, a->u->capacite_max);
    afficherMAX(a->fd);
}

void afficherREAL(AVLusine *a) {
    if (a== NULL){
        return;
    }
    afficherREAL(a->fg);
    printf("%s;%.4f\n", a->u->id_usine, a->u->real_total);
    afficherREAL(a->fd);
}

int main(int arc, char *argv[]) {
    if (arc != 2) {
        fprintf(stderr, "Usage: %s <1|2|3>\n", argv[0]);
        fprintf(stderr, "1: SRC, 2: MAX, 3: REAL\n");
        return EXIT_FAILURE;
    }
    int choix = atoi(argv[1]);
    AVLusine *Usinetraitementmax = NULL;

    switch (choix) {
        case 1:
            Usinetraitementmax = lireFichierSRC("vol_captation.txt", Usinetraitementmax);
            printf("identifiant; source volume(M.m3/year):(SRC)\n");
            afficherSRC(Usinetraitementmax);
            break;
    
        case 2:
            Usinetraitementmax = lireFichierMax("vol_max.txt", Usinetraitementmax);
            printf("identifiant; max volume(M.m3/year):(MAX)\n");
            afficherMAX(Usinetraitementmax);
            break;
    
        case 3:
            Usinetraitementmax = lireFichierReal("vol_real.txt", Usinetraitementmax);
            printf("identifiant; real volume(M.m3/year):(REAL)\n");
            afficherREAL(Usinetraitementmax);
            break;
    
        default:
            fprintf(stderr, "Choix invalide. Utilisez 1, 2 ou 3.\n");
            return EXIT_FAILURE;
    }
    return 0;
}