
#include "projet.h"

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
    // Comparaison des identifiants
    int cmp = strcmp(u->id_usine, a->u->id_usine);

    if (cmp == 0) {  // si meme id : fusion
        a->u->capacite_max += u->capacite_max;
        a->u->src_total += u->src_total;
        a->u->real_total += u->real_total;
        free(u->id_usine);
        free(u);
        return a;
    }

    if (cmp < 0) {
        a->fg = insererUsine(a->fg, u);
      
    } else {
        a->fd = insererUsine(a->fd, u);
       
    }
    return equilibrerUsine(a);
}

AVLusine* rechercherUsine(AVLusine *a, const char *id) {
    if (a== NULL){
        return NULL;
    }
    //comparaison
    int cmp = strcmp(id, a->u->id_usine);
    if (cmp == 0){ // id trouvé
        return a;
    }
    else if (cmp < 0){ // chercher a gauche
        return rechercherUsine(a->fg, id);
    }
    else{ // chercher a droite
    return rechercherUsine(a->fd, id);
}
}
AVLusine* lireFichierMax(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier max");
        return arbre;
    }

    char ligne[100];
    //on fait tant que le fichier n'est pas fini
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        float volume;

        // lecture format : id;volume
        if (sscanf(ligne, "%49[^;];%f", idusine, &volume) == 2) {

            Usine *u = malloc(sizeof(Usine));
            if (!u) exit(EXIT_FAILURE);
            u->id_usine = strdup(idusine);
            u->capacite_max = volume/1000; // conversion en millions m3
            u->src_total = 0;
            u->real_total = 0;

            arbre = insererUsine(arbre, u);
        }
    }

    fclose(f);
    return arbre;
}

float calculerVolumeReel(float capte, float fuite) {
    // calcule le volume réel après pertes
    return capte=(capte * (1 - fuite/100))/1000;
}

AVLusine* lireFichierSRC(const char *nom, AVLusine *arbre) {
    FILE *f = fopen(nom, "r");
    if (!f) {
        perror("Erreur ouverture fichier src");
        return arbre;
    }

    char ligne[100];
     //on fait tant que le fichier n'est pas fini
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        float capte;
        // format : id usine;capa traitement
        if (sscanf(ligne, "%49[^;];%f", idusine, &capte) == 2) {
            Usine *u = malloc(sizeof(Usine));
            if (!u) exit(EXIT_FAILURE);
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
     //on fait tant que le fichier n'est pas fini
    while (fgets(ligne, sizeof(ligne), f)) {

        char idusine[50];
        float capte;
        float fuite;
          // format : id usine;capte;fuite
        if (sscanf(ligne, "%49[^;];%f;%f", idusine, &capte, &fuite) == 3) {
            Usine *u = malloc(sizeof(Usine));
            if (!u) exit(EXIT_FAILURE);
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
