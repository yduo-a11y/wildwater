#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "projet.h"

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
