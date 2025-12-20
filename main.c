
#include "projet.h"

int main(int arc, char *argv[]) {
    if (arc != 2) {
        fprintf(stderr, "Usage: %s <1|2|3>\n", argv[0]);
        fprintf(stderr, "1: SRC, 2: MAX, 3: REAL\n");
        	exit(1);
    }
    int choix = atoi(argv[1]);
    AVLusine *racine = NULL;
    
    switch (choix) {
        case 1:
            racine = lireFichierSRC("vol_captation.dat", racine);
            printf("identifiant; source volume(M.m3/year):(SRC)\n");
            afficherSRC(racine);
            break;
    
        case 2:
            
            racine = lireFichierMax("vol_max.dat", racine);
            printf("identifiant; max volume(M.m3/year):(MAX)\n");
            afficherMAX(racine);
            break;
    
        case 3:
            racine = lireFichierReal("vol_real.dat", racine);
            printf("identifiant; real volume(M.m3/year):(REAL)\n");
            afficherREAL(racine);
            break;
    
        default:
            fprintf(stderr, "Choix invalide. Utilisez 1, 2 ou 3.\n");
            return EXIT_FAILURE;
    }
    libererAVL(racine);
    return 0;
}
