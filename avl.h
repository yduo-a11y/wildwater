#ifndef AVL_H
#define AVL_H

#include "usine.h"

AVLusine* rotationDroiteUsine(AVLusine *a);
AVLusine* rotationGaucheUsine(AVLusine *a);
AVLusine* doubleRotationDroiteUsine(AVLusine *a);
AVLusine* doubleRotationGaucheUsine(AVLusine *a);
AVLusine* equilibrerUsine(AVLusine *a);

#endif
