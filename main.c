#include <stdio.h>
#include "usine.h"

int main() {
    AVLusine *root = NULL;

    root = lireFichierUsine("usine.txt", root);
    root = lireFichierSources("source.txt", root);

    printf("\nSRC\n");
    afficherSRC(root);

    printf("\nMAX\n");
    afficherMAX(root);

    printf("\nREAL\n");
    afficherREAL(root);
    libererAVL(root);
    return 0;
}
