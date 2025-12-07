#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Structures
typedef struct Usine Usine;
typedef struct Troncon Troncon;
typedef ArbreUsines ArbreUsines;

struct Usine {
    char *identifiant;
    Troncon *troncons;
    int nb_troncons;
    int capacite_troncons;
    double volume_entree;       // volume entrant (k.m3)
} ;

struct Troncon {
    Usine *enfant;
    double fuite;      // en %
};

struct ArbreUsines {
    char *id;
    Usine *usine;
    ArbreUsines *gauche;
    ArbreUsines *droite;
    int hauteur;
};


int hauteur(ArbreUsines *n) {
    return n ? n->hauteur : 0;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

ArbreUsines* rotation_droite(ArbreUsines *y) {
    ArbreUsines *x = y->gauche;
    ArbreUsines *T2 = x->droite;

    x->droite = y;
    y->gauche = T2;

    y->hauteur = 1 + max(hauteur(y->gauche), hauteur(y->droite));
    x->hauteur = 1 + max(hauteur(x->gauche), hauteur(x->droite));

    return x;
}

ArbreUsines* rotation_gauche(ArbreUsines *x) {
    ArbreUsines *y = x->droite;
    ArbreUsines *T2 = y->gauche;

    y->gauche = x;
    x->droite = T2;

    x->hauteur = 1 + max(hauteur(x->gauche), hauteur(x->droite));
    y->hauteur = 1 + max(hauteur(y->gauche), hauteur(y->droite));

    return y;
}

int equilibre(ArbreUsines *n) {
    return n ? hauteur(n->gauche) - hauteur(n->droite) : 0;
}

ArbreUsines* avl_inserer(ArbreUsines *racine, char *cle, Usine *u) {
    if (!racine) {
        ArbreUsines *n = malloc(sizeof(ArbreUsines));
        n->id = cle;
        n->usine = u;
        n->gauche = n->droite = NULL;
        n->hauteur = 1;
        return n;
    }

    int cmp = strcmp(cle, racine->cle);
    if (cmp < 0)
        racine->gauche = avl_inserer(racine->gauche, cle, u);
    else if (cmp > 0)
        racine->droite = avl_inserer(racine->droite, cle, u);
    else
        return racine;  // déjà présent

    racine->hauteur = 1 + max(hauteur(racine->gauche), hauteur(racine->droite));

    int eq = equilibre(racine);

    if (eq > 1 && strcmp(cle, racine->gauche->cle) < 0)
        return rotation_droite(racine);

    if (eq < -1 && strcmp(cle, racine->droite->cle) > 0)
        return rotation_gauche(racine);

    if (eq > 1 && strcmp(cle, racine->gauche->cle) > 0) {
        racine->gauche = rotation_gauche(racine->gauche);
        return rotation_droite(racine);
    }

    if (eq < -1 && strcmp(cle, racine->droite->cle) < 0) {
        racine->droite = rotation_droite(racine->droite);
        return rotation_gauche(racine);
    }

    return racine;
}

Usine* avl_rechercher(ArbreUsines *racine, char *cle) {
    if (!racine) {
        return NULL;
    }
    int cmp = strcmp(cle, racine->cle);
    if (cmp == 0){
        return racine->usine;
    }
    else if (cmp < 0) {
        return avl_rechercher(racine->gauche, cle);
    }
    return avl_rechercher(racine->droite, cle);
}

// Ajout troncon 

void ajouter_troncon(Usine *parent, Usine *enfant, double fuite) {
    if (parent->nb_troncons == parent->capacite_troncons) {
        parent->capacite_troncons = parent->capacite_troncons == 0 ? 2 : parent->capacite_troncons * 2;
        parent->troncons = realloc(parent->troncons, parent->capacite_troncons * sizeof(Troncon));
    }
    parent->troncons[parent->nb_troncons].enfant = enfant;
    parent->troncons[parent->nb_troncons].fuite_pourcent = fuite;
    parent->nb_troncons++;
}

//Calcul recursif des fuites

double calculer_fuites(Usine *u, double volume_entree) {

    double total_fuites = 0.0;

    for (int i = 0; i < u->nb_troncons; i++) {
        Troncon *t = &u->troncons[i];

        double fuite = volume_entree * (t->fuite_pourcent / 100.0);
        total_fuites += fuite;

        double volume_apres_fuite = volume_entree - fuite;

        int nb_enfants = u->nb_troncons;
        double volume_par_enfant = volume_apres_fuite / nb_enfants;

        total_fuites += calculer_fuites(t->enfant, volume_par_enfant);
    }

    return total_fuites;
}

// Programme principal

int main(int argc, char **argv) {

    if (argc != 3) {
        fprintf(stderr, "Usage : ./programme_leaks fichier.csv \"Identifiant usine\"\n");
        return 1;
    }

    char *fichier = argv[1];
    char *id_usine = argv[2];


    // Exemple minimal : usine racine vide 
    Usine *racine = malloc(sizeof(Usine));
    racine->identifiant = strdup(id_usine);
    racine->nb_troncons = 0;
    racine->capacite_troncons = 0;
    racine->troncons = NULL;
    racine->volume_entree = 1000000;  // exemple : 1 million de m3

    double pertes = calculer_fuites(racine, racine->volume_entree);

    printf("%.6f\n", pertes / 1000.0 / 1000.0);  // conversion en M.m3

    return 0;
}
