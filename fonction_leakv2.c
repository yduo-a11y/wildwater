#include <leak.h>

int calcul_source(FILE *f, float *leak_total, float *volume_reel) {
    int volume;
    float coef;
     while (fscanf(f, "%d;%f", &volume, &coef) == 2) {
        *volume_reel+=volume*(1.0f - coef);
        *leak_total+=volume*coef;
    }
     if (!feof(f)) {
        return 1;  // erreur de format ou lecture
    }
    return 0;
} 

Reseaux* creation_chainon(float a,const char* id){
  Reseaux* r=malloc(sizeof(Reseaux));
  if(r==NULL){
    exit(2);
  }  
  strncpy(r->id, id, sizeof(r->id) - 1);
  r->id[sizeof(r->id) - 1] = '\0';
  r->pfuite = a;
  r->volume_reel = 0.0f;
  r->nbnoeux = 0;
  r->suivant = NULL;
  r->aval = NULL;
  r->amont = NULL;

    return r;
}

float calcul_leak_usine(Reseaux* a){
  if(a==NULL){
    return 0;
  } 
  float part = a->amont->volume_reel / a->amont->nbnoeux;
  a->volume_reel=a->amont->volume_reel/a->amont->nbnoeux*(1-a->pfuite); //calcul du volume réel qui passe par la jonction
  return part*a->pfuite+calcul_leak_usine(a->aval)+calcul_leak_usine(a->suivant); //parcours de la liste chaînée pour connaître la valeur total de leak
  }
  
  Avl* creer_noeud_avl(const char* id, Reseaux* r) {
    Avl* a = malloc(sizeof(Avl));
    if (a==NULL){
      return exit 6;
    }
    strncpy(a->id, id, sizeof(a->id) - 1);
    a->id[sizeof(a->id) - 1] = '\0';
    a->fg = NULL;
    a->fd = NULL;
    a->h = 0;
    a->adresse_chainon = r;

    return a;
}

AVL* insertionAVL(AVL* a, int e, int *h)
{
    if (a == NULL)
    {           // Si l'arbre est vide, crée un nouveau nœud
        *h = 1; // La hauteur a augmenté
        return creerAVL(e);
    }
    else if (e < a->value)
    { // Si l'élément est plus petit, insérer à gauche
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h; // Inverse l'impact de la hauteur
    }
    else if (e > a->value)
    { // Si l'élément est plus grand, insérer à droite
        a->fd = insertionAVL(a->fd, e, h);
    }
    else
    { // Élément déjà présent
        *h = 0;
        return a;
    }

    // Mise à jour du facteur d'équilibre et rééquilibrage si nécessaire
    if (*h != 0)
    {
        a->eq += *h;
        a = equilibrerAVL(a);
        *h = (a->eq == 0) ? 0 : 1; // Mise à jour de la hauteur
    }
    return a;
}
