#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "prototypes.h"
#include "year_data.h"
#include "crashdata.h"
void age_data(char *fichier);
int main(int argc, char *argv[]){ //vérification que le nombre de paramètres est le bon
if(argc != 3){
printf("Erreur. Les arguments sont invalides\n");
return 1 ;
}
// ici on récupère les arguments 
char *mode = argv[1] ;
char *fichier = argv[2] ;
// traitement du fichier en fonction du mode choisi
if(strcmp(mode,"YEAR_DATA") == 0){
year_data(fichier) ;
}
else if(strcmp(mode, "AGE_DATA") == 0){
age_data(fichier) ;
}
else if(strcmp(mode, "CRASH_DATA") == 0){
avl_crash *racine = chargerCrashData(fichier);
    int annee;
    long long collision;
    printf("Annee:");
    scanf("%d",&annee);
    printf("Collision id:");
    scanf("%lld",&collision);
    afficherAccident(rechercherAccident(racine, calculerIdAccident(annee, collision)));
    libererAVL(racine);
    return 0;
}

else{
printf("Mode n'existe pas. Erreur.\n") ;
return 1 ;
}
return 0 ;
}
