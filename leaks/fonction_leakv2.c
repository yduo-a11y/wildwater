#include <leak.h>

int calcul_source(FILE *f, float *volume_reel) {
    int volume;
    float coef;
     while (fscanf(f, "%d;%f", &volume, &coef) == 2) {
        *volume_reel+=volume*(1.0f - coef);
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


  
Avl* creer_noeud_avl(const char* id, Reseaux* r) {
  Avl* a = malloc(sizeof(Avl));    
  if (a==NULL){
    exit(6);
  }
  strncpy(a->id, id, sizeof(a->id) - 1);
  a->id[sizeof(a->id) - 1] = '\0';
  a->fg = NULL;
  a->fd = NULL;
  a->h = 0;
  a->adresse_chainon = r;
  return a;
}


Avl* equilibrerAVL(Avl* a){
    if (a->h >= 2){
        if (a->fd->h >= 0){
            return rotationGauche(a); 
        }
        else{
            return doubleRotationGauche(a); 
        }
    }
    else if (a->h <= -2){ 
        if (a->fg->h <= 0){
            return rotationDroite(a);
        }
        else{
            return doubleRotationDroite(a);
        }
    }
    return a; 
}

Avl* rotationGauche(Avl* a){
    Avl* pivot = a->fd; 
    int eq_a = a->h, eq_p = pivot->h;
    a->fd = pivot->fg; 
    pivot->fg = a;         
    a->h = eq_a - max(eq_p, 0) - 1;
    pivot->h = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
    return pivot; 
}

Avl* rotationDroite(Avl* a){
    Avl* pivot = a->fg; 
    int eq_a = a->h, eq_p = pivot->h;
    a->fg = pivot->fd; 
    pivot->fd = a;     
    a->h = eq_a - min(eq_p, 0) + 1;
    pivot->h = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    return pivot;
}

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


Avl* doubleRotationGauche(Avl* a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

Avl* doubleRotationDroite(Avl* a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}


Avl* insererAvl(Avl* a, Avl* nouveau, int *hauteur){
    if (a == NULL){
        *hauteur = 1;
        return nouveau;
    }
    else if (strcmp(nouveau->id, a->id) < 0){
        a->fg = insererAvl(a->fg, nouveau, hauteur);
        *hauteur = -*hauteur;
    }
    else if (strcmp(nouveau->id, a->id) > 0){
        a->fd = insererAvl(a->fd, nouveau, hauteur);
    }
    else{
        *hauteur = 0;
        return a;
    }
    if (*hauteur != 0){
        a->h += *hauteur;
        a = equilibrerAVL(a);
        *hauteur = (a->h == 0) ? 0 : 1;
    }

    return a;
}


Reseaux* recherche_amont_avl(Avl* a, const char* id){
    if (a == NULL){ 
        return NULL;
    }
    int cmp = strcmp(id, a->id);
    if (cmp == 0){
      return a->adresse_chainon;
    }
    else if (cmp < 0){
      return recherche_amont_avl(a->fg, id);
    }
    else return recherche_amont_avl(a->fd, id);
}

void insertion_chainon(Reseaux* chainon_amont,Reseaux* nvjonction){
   if (chainon_amont == NULL) {   
        fprintf(stderr, "Erreur : chainon amont NULL, impossible d'insérer la jonction.\n");
        return; 
    }
  Reseaux* tmp=chainon_amont;
  if(tmp->aval==NULL){
    tmp->aval=nvjonction;
    tmp->nbnoeux+=1;
    nvjonction->amont=tmp;
  }
  else{
    tmp=tmp->aval;
    while(tmp->suivant!=NULL){
      tmp=tmp->suivant;
    }
    tmp->suivant=nvjonction;
    chainon_amont->nbnoeux+=1;
    nvjonction->amont=chainon_amont;
  }
}

void free_Avl_et_chainon(Avl* a){
    if (a == NULL) return;
    free_Avl_et_chainon(a->fg);
    free_Avl_et_chainon(a->fd);

    free(a->adresse_chainon);
    free(a);
}

float calcul_leak_usine(Reseaux* a){//calcul l'ensemble des fuites après l'usine
  if(a==NULL){
    return 0;
  } 
  a->volume_reel=a->amont->volume_reel/a->amont->nbnoeux*(1-a->pfuite); //calcul du volume réel qui passe par la jonction
  return a->amont->volume_reel / a->amont->nbnoeux*a->pfuite+calcul_leak_usine(a->aval)+calcul_leak_usine(a->suivant); //parcours de la liste chaînée pour connaître la valeur total de leak
}






void parcoursInfixe(Avl* a) {
    if (a != NULL) {
        // Parcours du sous-arbre gauche
        parcoursInfixe(a->fg);

        // Traitement du nœud (affichage)
        fprintf(stderr,"ID: %s | Hauteur: %d\n", a->id, a->h);

        // Parcours du sous-arbre droit
        parcoursInfixe(a->fd);
    }
}


