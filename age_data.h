#include "prototypes.h"
void age_data.h(char *fichier){
FILE *f = fopen(fichier, r) ; // ouverture du fichier en mode lecture 
if(F == NULL){ // vérification 
printf("Erreur pendant ouverture du fichier.\n") ;
return ;
}
char ligne[512] ;
while(fgets(ligne, sizeof(ligne), f) != NULL){ //on récupère ligne par ligne
char colonne[256] ;
int i = 0 ;
while(ligne[i] != ';' && ligne[i] != '\0'){
colonne[i] = ligne[i] ;
i++ ;
}
colonne[i] = '\0'
}

fclose(fichier) ;

}
