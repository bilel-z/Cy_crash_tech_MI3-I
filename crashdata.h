#ifndef CRASHDATA_H
#define CRASHDATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SEP
#define SEP ";"   /* séparateur du CSV*/
#endif


typedef struct avl_crash avl_crash;

struct victime {
    int type;
    int genre;
    int age;
    int gravite;
    victime *pnext;
}victime;

struct vehicule {
    char vehicule[4];          
    int purpose;
    vehicule *pnext;
    victime *pListeVictimes;
}vehicule;

struct avl_crash {
    long long id_accident;
    int equilibre;
    avl_crash *pGauche;
    avl_crash *pDroit;
    vehicule *pListeVehicules;
}avl_crash;

/* Fichiers */
FILE *ouvrirFichier(char *nom_fichier);
void fermerFichier(FILE *fichier);
int estVide(char *s);
char *lireLigne(FILE *fichier);


void error(int code);

/* AVL */
long long calculerIdAccident(int annee, long long collision_id);
avl_crash *rechercherAccident(avl_crash *racine, long long id_accident);
vehicule *TrouverOuAjouterVehicule(avl_crash *acc, char *id_veh, int purpose);
void ajouterVictime(vehicule *v, int type, int genre, int age, int gravite);
avl_crash *chargerCrashData(char *nom_fichier);
void afficherAccident(avl_crash *a);
void libererAVL(avl_crash *r);

#endif
