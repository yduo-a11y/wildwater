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

//src: volume total capté depuis les sources.

//structure source
typedef struct source{
    char *id_source;    // identifiant source
    char *id_usine;    // identifiant usine associée
    float fuite;       // pourcentage fuite du tronçon
    int source_capte; // capacité de la source d'eau associée
    } Source;

//AVL avec des sources;

typedef struct AVLsource {
    Source* source; // pointeur vers la structure Source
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

typedef struct AVLusine AVLusine; // prototype pour AVLusine pour l'utilisation dans les fonction suivante
void ajouterSourceUsine(AVLusine *arbreUsine, Source *s); // prototype de la fonction pour l'utiliser dans les fonction suivante


AVLsource* lireFichierSources(const char *nomfichier, AVLsource *arbre, AVLusine *arbreUsine) {
    FILE *f = fopen(nomfichier, "r");
    if (!f) {
        perror("Erreur ouverture fichier");
        return arbre;
    }

    char idsource[20], idusine[20]; // identifiants des sources et des usines
    float fuite;
    int volume;

    while (fscanf(f, "%s %s %d %f", idsource, idusine, &volume, &fuite) == 4) { // tant que la lecture est correcte on lit les données
        Source *s = malloc(sizeof(Source)); 
        s->id_source = strdup(idsource);   // copie dynamique de l'identifiant source
        s->id_usine = strdup(idusine);     // copie dynamique de l'identifiant usine
        s->fuite = fuite;
        s->source_capte = volume;

        arbre = insererSource(arbre, s); // insertion de la source dans l'AVL des sources
        ajouterSourceUsine(arbreUsine, s); // ajout de la source à l'usine correspondante dans l'AVL des usines
    }

    fclose(f);
    return arbre;
}

int totalCapte(AVLsource *a) {
    if (a == NULL) { // arbre vide
        return 0;
    }
    return a->source->source_capte + totalCapte(a->fg) + totalCapte(a->fd); // somme récursive des volumes captés
}
//max: volume max de traitement de l'usine.

typedef struct usine {
    char *id_usine;   // identifiant usine
    int capacite_max; // capacité / volume max géré
    int src_total;     // somme des volumes captés par les sources
    float real_total;  // somme du volume réellement traité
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

    u->src_total = 0; 
    u->real_total = 0;
    int cmp = strcmp(u->id_usine, a->u->id_usine); // comparaison des identifiants des usines

    if (cmp == 0) { // Fusion : même identifiant = on additionne
        a->u->capacite_max += u->capacite_max;
        return a;
    }
    else if (cmp < 0) { // si l'identifiant est plus petit, on va à gauche
        a->fg = insererUsine(a->fg, u);
        a->eq--;
    }
    else { // sinon on va à droite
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

    char idusine[20]; // identifiant de l'usine
    int volume;

    while (fscanf(f, "%s %d", idusine, &volume) == 2) {
        Usine* u = malloc(sizeof(Usine));
        u->id_usine = strdup(idusine); // copie dynamique de l'identifiant
        u->capacite_max = volume;
        arbre = insererUsine(arbre, u); // insertion de l'usine dans l'AVL des usines
    }

    fclose(f);
    return arbre;
}

//real: volume réellement traité par l'usine.
AVLusine* rechercherUsine(AVLusine *a, const char *id_usine) {
    if (a == NULL) {
        return NULL;
    }

    int cmp = strcmp(id_usine, a->u->id_usine);
    if (cmp == 0) {
        return a;
    } 
    else if (cmp < 0) {
        return rechercherUsine(a->fg, id_usine);
    } 
    else {
        return rechercherUsine(a->fd, id_usine);
    }
}

float calculerVolumeReel(Source *s) {
    return s->source_capte * (1 - s->fuite / 100.0); // calcul du volume réellement traité en tenant compte de la fuite calcul avec pourcentage
}

void ajouterSourceUsine(AVLusine *arbreUsine, Source *s) {
    AVLusine *usineNode = rechercherUsine(arbreUsine, s->id_usine); // recherche de l'usine correspondante 
    if (usineNode != NULL) {// si l'usine est trouvée
        usineNode->u->src_total += s->source_capte; // mise à jour du volume total capté
        usineNode->u->real_total += calculerVolumeReel(s); // mise à jour du volume réellement traité
    }
}

void afficherVolumeReel(AVLusine *a) {
    if (a != NULL) {
        afficherVolumeReel(a->fg);
        // Affichage des informations de l'usine
        printf("Usine ID: %s, Volume réellement traité: %.2f million de m3 (volume fourni par les sources: %d)\n", a->u->id_usine, a->u->real_total, a->u->src_total);
        afficherVolumeReel(a->fd);// appel récursif pour les sous-arbres gauche et droit
    }
}

int main() {
    AVLsource *arbreSources = NULL;
    AVLusine *Usinetraitementmax = NULL;

    Usinetraitementmax = lireFichierUsine("usine.txt", Usinetraitementmax);// lecture des usines depuis le fichier pour construire l'AVL des usines
    arbreSources = lireFichierSources("source.txt", arbreSources, Usinetraitementmax);// lecture des sources depuis le fichier pour construire l'AVL des sources et mettre à jour les usines

    printf("\nListe des usines dans l'AVL:\n");
    afficherUsines(Usinetraitementmax);// affichage des usines dans l'AVL
    printf("\nListe des sources dans l'AVL:\n");
    afficherSource(arbreSources); //affichage des sources dans l'AVL
    totalCapte(arbreSources);// calcul du volume total capté par les sources
    printf("\nVolume total capté par les sources: %d million de m3\n", totalCapte(arbreSources));

    printf("\nvolume reellement traité par chaque usine:\n");
    afficherVolumeReel(Usinetraitementmax);// affichage du volume réellement traité par chaque usine en prenant en compte les fuites

    return 0;
}

