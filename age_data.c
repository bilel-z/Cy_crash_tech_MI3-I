#include "prototypes.h"
void age_data(char *fichier){
FILE *f = fopen(fichier, "r") ; // ouverture du fichier en mode lecture 
if(f == NULL){ // vérification 
printf("Erreur pendant ouverture du fichier.\n") ;
return ;
}
char ligne[512] ;
NAccident *liste = NULL ; // début liste chaînéé où chaque chainon est un accident
while(fgets(ligne, sizeof(ligne), f) != NULL){ //on récupère ligne par ligne
int annee = 0 ;
int type = 0 ;
int genre = 0 ;
int annee_naissance = 0 ;
int indice = 0 ; //indice sera utile pour le switch plus tard
char *colonne = strtok(ligne, ";") ; // on définit la colonne comme morceau de ligne
while(colonne != NULL) { // on récupère colonne par colonne
switch(indice){ // on remplit les variables avec les colonnes qui leur correspondent
  case 0 :
  annee = atoi(colonne) ;
  break ;
  case 4 :
  type = atoi(colonne) ;
  break ;
  case 6 :
  genre = atoi(colonne) ;
  break ;
  case 7 :
  annee_naissance = atoi(colonne) ;
  break ;
}
indice++ ;
colonne = strtok(NULL, ";");
}
int age = annee - annee_naissance ;
NAccident *nouveau = malloc(sizeof(NAccident)) ;
if(nouveau == NULL){
fclose(f) ;
return ;
}
nouveau->age = age ;
nouveau->type_de_personnes = type ;
nouveau->genre = genre ;
nouveau->suivant = liste ;
liste = nouveau ;
}
// on a obtenu une liste chainée où chaque chainon est un accident avec l'âge et les autres caractéristiques qui nous interesse 
// il faut donc faire une liste chainée où chaque chainon est un âge avec les caractéristiques moyennes associées à cet âge pour les accidents
NAge *liste2 = NULL ;
while(liste != NULL){
int a = liste->age ;
}
fclose(f) ;
}
