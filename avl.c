#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "projet.h"

int min(int a, int b){
    return (a < b) ? a : b;
}

int max(int a, int b){
    return (a > b) ? a : b;
}

int min3(int a, int b, int c){
    int m = a;
    if (b < m) m = b;
    if (c < m) m = c;
    return m;
}

int max3(int a, int b, int c) {
    int m = a;
    if (b > m) m = b;
    if (c > m) m = c;
    return m;
}


AVLusine* rotationDroiteUsine(AVLusine *a) {
    AVLusine *pivot = a->fg;
    int eq_a = a->eq, eq_p = pivot->eq;
    a->fg = pivot->fd;
    pivot->fd = a;
    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);
    return pivot;
}

AVLusine* rotationGaucheUsine(AVLusine *a) {
    AVLusine *pivot = a->fd;
    int eq_a = a->eq, eq_p = pivot->eq;
    a->fd = pivot->fg;
    pivot->fg = a;
    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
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
    if(a->eq == 2){ // Déséquilibre à droite
        if(a->fd->eq >= 0){
            a= rotationGaucheUsine(a);
        } 
        else {
            a= doubleRotationGaucheUsine(a);
        }
    }
    else if (a->eq == -2) {// Déséquilibre à gauche
        if (a->fg->eq <= 0) {
            a = rotationDroiteUsine(a);
        } 
        else {
            a = doubleRotationDroiteUsine(a);
        }
    }
    return a;
}
