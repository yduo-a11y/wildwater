
#include "projet.h"

int main(int arc, char *argv[]) {
    // Vérification du nombre d'arguments : on attend exactement 1 argument en plus du programme (ex: ./projet 1)
    if (arc != 2) {
        fprintf(stderr, "Usage: %s <1|2|3>\n", argv[0]);
        fprintf(stderr, "1: SRC, 2: MAX, 3: REAL\n");
        	exit(1);
    }
    int choix = atoi(argv[1]); // Conversion de l'argument en entier
    AVLusine *racine = NULL;

    // Selon le choix de l'utilisateur, on lit un fichier et on affiche le type de volume
    switch (choix) {
        case 1:// Cas SRC
            racine = lireFichierSRC("vol_captation.dat", racine);
            printf("identifiant; source volume(M.m3/year):(SRC)\n");
            afficherSRC(racine);
            break;
    
        case 2:// Cas MAX
            
            racine = lireFichierMax("vol_max.dat", racine);
            printf("identifiant; max volume(M.m3/year):(MAX)\n");
            afficherMAX(racine);
            break;
    
        case 3:// Cas REAL
            racine = lireFichierReal("vol_real.dat", racine);
            printf("identifiant; real volume(M.m3/year):(REAL)\n");
            afficherREAL(racine);
            break;
    
        default: // si saisie incorrecte
            fprintf(stderr, "Choix invalide. Utilisez 1, 2 ou 3.\n");//affiche un message d'erreur à la suite 
            return EXIT_FAILURE;
    }
    libererAVL(racine); // on libere la memoire de l'arbre
    return 0;
}
