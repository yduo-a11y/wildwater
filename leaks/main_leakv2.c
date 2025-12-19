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
  fprintf(stderr,"%s\n",argv[1]);
  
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
    fprintf(stderr,"\n\n");
    fprintf(stderr, "%s %s %f \n",id_amont, id_jonction,fuite);
    Reseaux* nvjonction=creation_chainon(fuite,id_jonction);//création du nouveau chainon
    fprintf(stderr,"fuite:%f (%p)\n",nvjonction->pfuite,(void*)nvjonction);
    Avl* avljonction=creer_noeud_avl(id_jonction,nvjonction);//création du nouveau noeud pour l'avl
    if(avljonction->adresse_chainon==nvjonction){
      fprintf(stderr,"l'adresse de avljonction->adresse_chainon est bien celle de nvjonction qui est (%p)\n",(void*)nvjonction);
    }  
    fprintf(stderr,"avljonction->id=%s\n",avljonction->id);
    avlusine=insererAvl(avlusine,avljonction,&hauteur);// on insère le nouveau noeud dans l'arbre existend
    
    parcoursInfixe(avlusine);
    
    Reseaux* chainon_amont=recherche_amont_avl(avlusine,id_amont);//on retrouve le chainon qui est en aval de notre jonction 
    
    fprintf(stderr,"le nom de l'amont de %s est %s\n",nvjonction->id,chainon_amont->id);
   
    insertion_chainon(chainon_amont,nvjonction);
    if (chainon_amont->amont == NULL) {  // Protection contre NULL
      a+=1;
      fprintf(stderr, "Erreur %d : id_amont '%s' introuvable, jonction '%s' ignorée\n",a, id_amont, id_jonction);
      continue;
    }
    
  }  
  fclose(f2);      

  leak_total+=calcul_leak_usine(usine->aval);
  leak_total=leak_total/1000;
  printf("%s;%f\n",argv[1],leak_total);
  free_Avl_et_chainon(avlusine);
  return 0;
}
