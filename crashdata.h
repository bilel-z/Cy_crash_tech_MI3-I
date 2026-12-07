#ifndef crashdata.h
#define crashdata.h
#include <stdio.h>
#include <stdlib.h>
typedef struct{
    long long id_accident;
    int equilibre;
    struct avl_crash* pGauche;
    struct avl_crash* pDroit;
    vehicule*pListeVehicules;
}avl_crash;

typedef struct{
    char vehicule[16];
    int purpose;
    struct vehicule*pnext;
    victime*pListevictimes;
}vehicule;

typedef struct{
    int type;
    int genre;
    struct victime*pnext;
    int age;
    int gravité;
}victime;

/*Fichiers*/
FILE* ouvrirFichier(char* nom_fichier) {
void fermerFichier(FILE* fichier){
int estVide(char *s) {
char* lireLigne(FILE* fichier)

/*AVL*/
long long calculerIdAccident(int annee, long long collision_id);
avl_crash* rechercherAccident(avl_crash* racine, long long id_accident);
