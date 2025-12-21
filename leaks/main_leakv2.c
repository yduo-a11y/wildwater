#include <leak.h>

int main(int argc, char **argv){
  if (argc < 2) {
        fprintf(stderr, "Usage: %s <id_usine>\n", argv[0]);
        return 1;
  }

  float leak_total=0.0f;
  float volume_reel=0.0f;
  int hauteur = 0;
  int a=0;
  
  FILE *f1 = fopen("sources_usine_leaks.dat","r");
  if (f1 == NULL) {
          exit(3);
  }
  calcul_source(f1,&volume_reel);
  fclose(f1);
  Reseaux* usine = creation_chainon(0.0f,argv[1]);
  usine->volume_reel = volume_reel;
  
  
  Avl* avlusine=creer_noeud_avl(argv[1],usine);
  
  FILE *f2 = fopen("jonctions_leak.dat","r");
  if (f2 == NULL) {
          return 4;
  }
  char ligne[70];
  char id_amont[25], id_jonction[25];
  float fuite=0;
  while (fgets(ligne, sizeof(ligne), f2)) {//remplissage de l'Avl et de la liste chainée
    if (sscanf(ligne, "%24[^;];%24[^;];%f",id_amont, id_jonction,&fuite) != 3) {
      return 5;  // ligne mal formée
    }
    
    Reseaux* nvjonction=creation_chainon(fuite,id_jonction);//création du nouveau chainon    
    Avl* avljonction=creer_noeud_avl(id_jonction,nvjonction);//création du nouveau noeud pour l'avl        
    avlusine=insererAvl(avlusine,avljonction,&hauteur);// on insère le nouveau noeud dans l'arbre existend    
    Reseaux* chainon_amont=recherche_amont_avl(avlusine,id_amont);//on retrouve le chainon qui est en aval de notre jonction 
    if(chainon_amont==NULL){
      fprintf(stderr,"%d\n",a);
      a+=1;
    }  
      
    
    insertion_chainon(chainon_amont,nvjonction);
    
    
  }  
  fclose(f2);      

  leak_total+=calcul_leak_usine(usine->aval);
  leak_total=leak_total/1000;
  printf("%s;%f\n",argv[1],leak_total);
  free_Avl_et_chainon(avlusine);
  return 0;
}
