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

    long long annee;
    long long collision;
    long long continuer = 1;
    while (continuer == 1) {
        printf("Annee : ");
        if (!lireEntier(&annee)) {
            printf("Entree invalide.\n");
            break;
        }
        printf("Collision id : ");
        if (!lireEntier(&collision)) {
            printf("Entree invalide.\n");
            break;
        }

        afficherAccident(rechercherAccident(racine, calculerIdAccident((int)annee, collision)));

        printf("Continuer ? (1 = oui, autre = non) : ");
        if (!lireEntier(&continuer)) continuer = 0;
    }

    libererAVL(racine);
    return 0;
}

else{
printf("Mode n'existe pas. Erreur.\n") ;
return 1 ;
}
return 0 ;
}
