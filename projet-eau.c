#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int min(int a, int b, int c) {
    int m = a;
    if (b < m) m = b;
    if (c < m) m = c;
    return m;
}
int max(int a, int b, int c) {
    int m = a;
    if (b > m) m = b;
    if (c > m) m = c;
    return m;
}
int minInt(int a, int b) {
    return (a < b) ? a : b;
}
int maxInt(int a, int b) {
    return (a > b) ? a : b;
}

//src: volume total capté par les sources.

//structure source
typedef struct source{
    char *id_source;
    int source_capte; // capacité de la source d'eau associée
    } Source;

//AVL avec des sources;

typedef struct AVLsource {
    Source* source;
    struct AVLsource *fg;
    struct AVLsource *fd;
    int valeur;
    int eq;
} AVLsource;

AVLsource* creerSource(Source *source) {
    AVLsource *nouveau = malloc(sizeof(AVLsource));
    if(nouveau==NULL) {
        exit(EXIT_FAILURE);
    }
    nouveau->source = source;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->valeur =0;
    nouveau->eq = 0;
    return nouveau;
}

AVLsource* rotationDroite(AVLsource *a) {
    AVLsource *pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;
    int eq_a = a->eq, eq_pivot = pivot->eq;
    a->eq = eq_a - minInt (eq_pivot, 0) + 1;
    pivot->eq = max(eq_a + 2, eq_pivot + eq_a + 2, eq_pivot + 1);
    return pivot;
}

AVLsource* rotationGauche(AVLsource *a) {
    AVLsource *pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;
    int eq_a = a->eq, eq_pivot = pivot->eq;
    a->eq = eq_a - maxInt (eq_pivot, 0) - 1;
    pivot->eq = min(eq_a - 2, eq_pivot + eq_a - 2, eq_pivot - 1);
    return pivot;
}

AVLsource* doubleRotationDroite(AVLsource *a) {
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

AVLsource* doubleRotationGauche(AVLsource *a) {
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

AVLsource* equilibrer(AVLsource *a) {
    if (a->eq == 2) {
        if (a->fd->eq >= 0) {
            a = rotationGauche(a);
        } else {
            a = doubleRotationGauche(a);
        }
    } else if (a->eq == -2) {
        if (a->fg->eq <= 0) {
            a = rotationDroite(a);
        } else {
            a = doubleRotationDroite(a);
        }
    }
    return a;
}

AVLsource* insererSource(AVLsource *a, Source *source) {
    if (a == NULL) {
        return creerSource(source);
    }
    int cmp = strcmp(source->id_source, a->source->id_source);
    
    if (cmp == 0) {
        a->source->source_capte += source->source_capte;
        return a;
    } 
    
    if (cmp < 0) {
        a->fg = insererSource(a->fg, source);
        a->eq--;
    } 
    else{
        a->fd = insererSource(a->fd, source);
        a->eq++;
    }
    return equilibrer(a);
}

void afficherSource(AVLsource *a) {
    if (a != NULL) {
        afficherSource(a->fg);
        printf("Source ID: %s, Source captée: %d\n", a->source->id_source,a->source->source_capte);
        afficherSource(a->fd);
    }
}

AVLsource* lireFichierSources(const char *nomfichier, AVLsource *arbre) {
    FILE *f = fopen(nomfichier, "r");
    if (!f) {
        perror("Erreur ouverture fichier");
        return arbre;
    }

    char id[20];
    int volume;

    while (fscanf(f, "%s %d", id, &volume) == 2) {
        Source *s = malloc(sizeof(Source));
        s->id_source = strdup(id);   // copie dynamique de l'identifiant
        s->source_capte = volume;

        arbre = insererSource(arbre, s);
    }

    fclose(f);
    return arbre;
}

//max: volume max de traitement de l'usine.

typedef struct usine {
    char *id_usine;   // identifiant usine
    int capacite_max; // capacité / volume max géré
} Usine;

typedef struct AVLusine {
    Usine *u;
    struct AVLusine *fg;
    struct AVLusine *fd;
    int eq;
} AVLusine;

AVLusine* insererUsine(AVLusine *a, Usine *u) {
    if (a == NULL) {
        AVLusine *n = malloc(sizeof(AVLusine));
        n->u = u;
        n->fg = n->fd = NULL;
        n->eq = 0;
        return n;
    }

    int cmp = strcmp(u->id_usine, a->u->id_usine);

    if (cmp == 0) {
        // Fusion : même identifiant => on additionne
        a->u->capacite_max += u->capacite_max;
        return a;
    }
    else if (cmp < 0) {
        a->fg = insererUsine(a->fg, u);
        a->eq--;
    }
    else {
        a->fd = insererUsine(a->fd, u);
        a->eq++;
    }

    return equilibrer(a);
}
void afficherUsines(AVLusine *a) {
    if (a != NULL) {
        afficherUsines(a->fg);
        printf("Usine ID: %s, Capacité max: %d\n", a->u->id_usine, a->u->capacite_max);
        afficherUsines(a->fd);
    }
}
Usine* lireFichierUsine(const char *nomfichier, AVLusine *arbre) {
    FILE *f = fopen(nomfichier, "r");
    if (!f) {
        perror("Erreur ouverture fichier");
        return arbre;
    }

    char id[20];
    int volume;

    while (fscanf(f, "%s %d", id, &volume) == 2) {
        Usine* u = malloc(sizeof(Usine));
        u->id_usine = strdup(id); // copie dynamique de l'identifiant
        u->capacite_max = volume;
        arbre = insererUsine(arbre, u);
    }

    fclose(f);
    return arbre;
}

int main() {
    AVLsource *arbreSources = NULL;
    AVLusine *Usinetraitementmax = NULL;

    arbreSources = lireFichierSources("source.txt", arbreSources);
    Usinetraitementmax = lireFichierUsine("usine.txt", Usinetraitementmax);

    printf("Liste des usines dans l'AVL:\n");
    afficherUsines(Usinetraitementmax);
    printf("Liste des sources dans l'AVL:\n");
    afficherSource(arbreSources);

    return 0;
 /*  AVLsource *arbreSources = NULL;

    Source *source1 = malloc(sizeof(Source));
    source1->id_source = "sourceA";
    source1->source_capte = 80;

    Source *source2 = malloc(sizeof(Source));
    source2->id_source = "sourceB";
    source2->source_capte = 120;

    Source *source3 = malloc(sizeof(Source));
    source3->id_source = "sourceC";
    source3->source_capte = 70;

    Source *source4 = malloc(sizeof(Source));
    source4->id_source = "sourceB";
    source4->source_capte = 400;

    arbreSources = insererSource(arbreSources, source1);
    arbreSources = insererSource(arbreSources, source2);
    arbreSources = insererSource(arbreSources, source3);
    arbreSources = insererSource(arbreSources, source4);
    printf("Liste des sources dans l'AVL:\n");
    afficherSource(arbreSources);
    return 0;
    */
}

