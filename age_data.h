#include "prototypes.h"
void age_data.h(char *fichier){
FILE *f = fopen(fichier, r) ; // ouverture du fichier en mode lecture 
if(F == NULL){ // vérification 
printf("Erreur pendant ouverture du fichier.\n") ;
return ;
}
char ligne[512] ;
while(fgets(ligne, sizeof(ligne), f) != NULL){ //on récupère ligne par ligne
char *colonne = strtok(ligne, ";") ; // on définit la colonne comme morceau de ligne
}

fclose(fichier) ;

}
