#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "prototypes.h"
void age_data(char *fichier){
FILE *f = fopen(fichier, "r") ; // ouverture du fichier en mode lecture 
if(f == NULL){ // vérification 
printf("Erreur pendant ouverture du fichier.\n") ;
return ;
}
char ligne[512] ;
fgets(ligne, sizeof(ligne), f) ; // on récupère la 1ère ligne celle où il y a les noms des colonnes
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
if(annee > 0 && annee_naissance > 0){
int age = annee - annee_naissance ;
if(age >= 0 && age <= 130){
NAccident *nouveau = malloc(sizeof(NAccident)) ;
if(nouveau == NULL){
while(liste != NULL){
NAccident *temp = liste ;
liste = liste->suivant ;
free(temp) ;
}
fclose(f) ;
return ;
}
nouveau->age = age ;
nouveau->type_de_personnes = type ;
nouveau->genre = genre ;
nouveau->suivant = liste ;
liste = nouveau ;
}
}
}
// on a obtenu une liste chainée où chaque chainon est un accident avec l'âge et les autres caractéristiques qui nous interesse 
// il faut donc faire une liste chainée où chaque chainon est un âge avec les caractéristiques associées à cet âge pour les accidents
NAccident *debut_liste = liste ;
NAge *liste2 = NULL;
while (liste != NULL) {
int a = liste->age;
// Vérifier si cet âge existe déjà dans liste2
int existe = 0;
NAge *recherche = liste2;
while (recherche != NULL) {
if (recherche->age == a) {
existe = 1;
break;
}
recherche = recherche->suivant;
}
// Si cet âge existe déjà, on passe au maillon suivant
if (existe == 1) {
liste = liste->suivant;
continue;
}
// Initialisation des compteurs
int countf = 0;
int counth = 0;
int countc = 0;
int countpr = 0;
int countpn = 0;
int countpe = 0;
int count_hommes_conducteurs = 0;
int count_hommes_passagers = 0;
int count_hommes_pietons = 0;
int count_femmes_conducteurs = 0;
int count_femmes_passagers = 0;
int count_femmes_pietons = 0;
// Parcours de la première liste pour compter les victimes du même âge
NAccident *temp = liste;
while (temp != NULL) {
if (a == temp->age) {
if(temp->genre == 1 && temp->type_de_personnes == 2){
count_hommes_passagers++;
}
else if(temp->genre == 1 && temp->type_de_personnes == 1){
count_hommes_conducteurs++;
}
else if(temp->genre == 1 && temp->type_de_personnes == 3){
count_hommes_pietons++;
}
else if(temp->genre == 2 && temp->type_de_personnes == 1){
count_femmes_conducteurs++;
}
else if(temp->genre == 2 && temp->type_de_personnes == 2){
count_femmes_passagers++;
}
else if(temp->genre == 2 && temp->type_de_personnes == 3){
count_femmes_pietons++;
}
if (temp->genre == 2) {
countf++;
}
else if (temp->genre == 1) {
counth++;
}
if (temp->type_de_personnes == 1) {
countc++;
}
else if (temp->type_de_personnes == 2) {
countpr++;
}
else if (temp->type_de_personnes == 3) {
countpn++;
}
countpe++;
}
temp = temp->suivant;
}
// Création du nouveau maillon NAge
NAge *nouveau2 = malloc(sizeof(NAge));
if (nouveau2 == NULL) {
while(debut_liste != NULL){
NAccident *temp = debut_liste ;
debut_liste = debut_liste->suivant;
free(temp);
}
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
nouveau2->age = a;
nouveau2->nb_personnes = countpe;
nouveau2->nb_femmes = countf;
nouveau2->nb_hommes = counth;
nouveau2->nb_conducteurs = countc;
nouveau2->nb_passagers = countpr;
nouveau2->nb_pietons = countpn;
nouveau2->nb_hommes_conducteurs = count_hommes_conducteurs;
nouveau2->nb_hommes_passagers = count_hommes_passagers;
nouveau2->nb_hommes_pietons = count_hommes_pietons;
nouveau2->nb_femmes_conducteurs = count_femmes_conducteurs;
nouveau2->nb_femmes_passagers = count_femmes_passagers;
nouveau2->nb_femmes_pietons = count_femmes_pietons ;
nouveau2->suivant = liste2;
liste2 = nouveau2;
// Passage au maillon suivant de NAccident
liste = liste->suivant;
}
while(debut_liste != NULL){
NAccident *temp = debut_liste ;
debut_liste = debut_liste->suivant ;
free(temp) ;
}
// Maintenant nous allons demander ce que l'utilisateur veut faire avec ces données
int restart = 0;
do{
printf("Que voulez-vous savoir ?\n") ;
int sa ;
printf("Voulez vous consulter des statistiques sur le genre par âge (dans ce cas rentré 0), des statistiques sur le type de personnes par âge (dans ce cas rentré 1) ou bien souhaitez vous les 2 en même temps (dans ce cas rentré 2) ?\n") ;
if(scanf("%d", &sa) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
int age_choisi ;
printf("Rentrez un âge.\n") ;
if(scanf("%d", &age_choisi) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
NAge *parcours = liste2 ;
NAge age_stats ;
int trouve = 0 ;
while(parcours != NULL){
if(parcours->age == age_choisi){
age_stats = *parcours ;
trouve = 1 ;
break ;
}
parcours = parcours->suivant ;
}
if(trouve == 0){
printf("Cette âge n'existe pas.\n") ;
}
else if(sa == 0){
int nb_genre = age_stats.nb_personnes;
if (nb_genre == 0) {
printf("Aucune donnee disponible sur le genre pour cet age.\n");
}
else {
int filtre_genre;
printf("Choisissez un genre :\n");
printf("0 - Tous\n");
printf("1 - Hommes\n");
printf("2 - Femmes\n");
if(scanf("%d", &filtre_genre) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
if(filtre_genre == 0){
float percent_hommes = (float) age_stats.nb_hommes / nb_genre * 100;
float percent_femmes = (float) age_stats.nb_femmes / nb_genre * 100;
printf("Chez les %d ans, il y a %.2f%% d'hommes et %.2f%% de femmes.\n", age_choisi, percent_hommes, percent_femmes);
}
else if (filtre_genre == 1) {
float percent_hommes = (float) age_stats.nb_hommes / nb_genre * 100;
printf("Chez les %d ans, il y a %.2f%% d'hommes.\n", age_choisi, percent_hommes);
}
else if (filtre_genre == 2) {
float percent_femmes = (float) age_stats.nb_femmes / nb_genre * 100;
printf("Chez les %d ans, il y a %.2f%% de femmes.\n", age_choisi, percent_femmes);
}
else {
printf("Choix invalide.\n");
}
}
}
else if(sa == 1){
//données sur le type de personnes
int nb_types = age_stats.nb_personnes;
if (nb_types == 0) {
printf("Aucune donnee disponible sur le type de personnes pour cet age.\n");
}
else{
int filtre_type;
printf("Choisissez un type de personne :\n");
printf("0 - Tous\n");
printf("1 - Conducteurs\n");
printf("2 - Passagers\n");
printf("3 - Pietons\n");
if(scanf("%d", &filtre_type) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
if(filtre_type == 0) {
float percent_conducteurs = (float) age_stats.nb_conducteurs / nb_types * 100;
float percent_passagers = (float) age_stats.nb_passagers / nb_types * 100;
float percent_pietons = (float) age_stats.nb_pietons / nb_types * 100;
printf("Chez les %d ans : %.2f%% de conducteurs, %.2f%% de passagers et %.2f%% de pietons.\n", age_choisi, percent_conducteurs, percent_passagers, percent_pietons);
}
else if (filtre_type == 1) {
float percent_conducteurs = (float) age_stats.nb_conducteurs / nb_types * 100;
printf("Chez les %d ans : %.2f%% de conducteurs.\n", age_choisi, percent_conducteurs);
}
else if (filtre_type == 2) {
float percent_passagers = (float) age_stats.nb_passagers / nb_types * 100;
printf("Chez les %d ans : %.2f%% de passagers.\n", age_choisi, percent_passagers);
}
else if (filtre_type == 3) {
float percent_pietons = (float) age_stats.nb_pietons / nb_types * 100;
printf("Chez les %d ans : %.2f%% de pietons.\n", age_choisi, percent_pietons);
}
else {
printf("Choix invalide.\n");
}
}
}
else if(sa == 2){
//données sur le genre et le type de personnes
int nb_carac_precises = age_stats.nb_personnes;
if(nb_carac_precises == 0){
printf("Aucune données disponible sur le genre et le type en même temps pour cet age.\n");
}
else{
int filtre_genre;
int filtre_type;
printf("Choisissez un genre :\n");
printf("0 - Tous\n");
printf("1 - Hommes\n");
printf("2 - Femmes\n");
if(scanf("%d", &filtre_genre) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
printf("Choisissez un type de personne :\n");
printf("0 - Tous\n");
printf("1 - Conducteurs\n");
printf("2 - Passagers\n");
printf("3 - Pietons\n");
if(scanf("%d", &filtre_type) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
if(filtre_type == 0 && filtre_genre == 0) {
int nb_genre = age_stats.nb_personnes;
int nb_types = age_stats.nb_personnes;
if(nb_genre == 0 || nb_types == 0){
printf("Aucune donnee disponible sur le genre pour cet age.\n");
}
else{
float percent_conducteurs = (float) age_stats.nb_conducteurs / nb_types * 100;
float percent_passagers = (float) age_stats.nb_passagers / nb_types * 100;
float percent_pietons = (float) age_stats.nb_pietons / nb_types * 100;
float percent_hommes = (float) age_stats.nb_hommes / nb_genre * 100;
float percent_femmes = (float) age_stats.nb_femmes / nb_genre * 100;
printf("Chez les %d ans : %.2f%% de conducteurs, %.2f%% de passagers et %.2f%% de pietons.\n", age_choisi, percent_conducteurs, percent_passagers, percent_pietons);
printf("Chez les %d ans, il y a %.2f%% d'hommes et %.2f%% de femmes.\n", age_choisi, percent_hommes, percent_femmes);
float percent_hommes_conducteurs = (float) age_stats.nb_hommes_conducteurs / nb_carac_precises * 100;
float percent_hommes_passagers = (float) age_stats.nb_hommes_passagers / nb_carac_precises * 100;
float percent_hommes_pietons = (float) age_stats.nb_hommes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs hommes, %.2f%% de passagers hommes et %.2f%% de pietons hommes.\n", age_choisi, percent_hommes_conducteurs, percent_hommes_passagers, percent_hommes_pietons);
float percent_femmes_conducteurs = (float) age_stats.nb_femmes_conducteurs / nb_carac_precises * 100;
float percent_femmes_passagers = (float) age_stats.nb_femmes_passagers / nb_carac_precises * 100;
float percent_femmes_pietons = (float) age_stats.nb_femmes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs femmes, %.2f%% de passagers femmes et %.2f%% de pietons femmes.\n", age_choisi, percent_femmes_conducteurs, percent_femmes_passagers, percent_femmes_pietons);
}
}
else if(filtre_genre == 0 && filtre_type == 1){
float percent_hommes_conducteurs = (float) age_stats.nb_hommes_conducteurs / nb_carac_precises * 100;
float percent_femmes_conducteurs = (float) age_stats.nb_femmes_conducteurs / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs femmes, %.2f%% de conducteurs hommes.\n", age_choisi, percent_femmes_conducteurs, percent_hommes_conducteurs);
}
else if(filtre_type == 2 && filtre_genre == 0){
float percent_hommes_passagers = (float) age_stats.nb_hommes_passagers / nb_carac_precises * 100;
float percent_femmes_passagers = (float) age_stats.nb_femmes_passagers / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de passagers femmes, %.2f%% de passagers hommes.\n", age_choisi, percent_femmes_passagers, percent_hommes_passagers);
}
else if(filtre_genre == 0 && filtre_type == 3){
float percent_hommes_pietons = (float) age_stats.nb_hommes_pietons / nb_carac_precises * 100;
float percent_femmes_pietons = (float) age_stats.nb_femmes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de pietons femmes, %.2f%% de pietons hommes.\n", age_choisi, percent_femmes_pietons, percent_hommes_pietons);
}
else if(filtre_genre == 1 && filtre_type == 0){
float percent_hommes_conducteurs = (float) age_stats.nb_hommes_conducteurs / nb_carac_precises * 100;
float percent_hommes_passagers = (float) age_stats.nb_hommes_passagers / nb_carac_precises * 100;
float percent_hommes_pietons = (float) age_stats.nb_hommes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs hommes, %.2f%% de passagers hommes et %.2f%% de pietons hommes.\n", age_choisi, percent_hommes_conducteurs, percent_hommes_passagers, percent_hommes_pietons);
}
else if(filtre_genre == 1 && filtre_type == 1){
float percent_hommes_conducteurs = (float) age_stats.nb_hommes_conducteurs / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs hommes.\n", age_choisi, percent_hommes_conducteurs);
}
else if(filtre_genre == 1 && filtre_type == 2){
float percent_hommes_passagers = (float) age_stats.nb_hommes_passagers / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de passagers hommes.\n", age_choisi, percent_hommes_passagers);
}
else if(filtre_genre == 1 && filtre_type == 3){
float percent_hommes_pietons = (float) age_stats.nb_hommes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de pietons hommes.\n", age_choisi, percent_hommes_pietons);
}
else if(filtre_genre == 2 && filtre_type == 0){
float percent_femmes_conducteurs = (float) age_stats.nb_femmes_conducteurs / nb_carac_precises * 100;
float percent_femmes_passagers = (float) age_stats.nb_femmes_passagers / nb_carac_precises * 100;
float percent_femmes_pietons = (float) age_stats.nb_femmes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs femmes, %.2f%% de passagers femmes et %.2f%% de pietons femmes.\n", age_choisi, percent_femmes_conducteurs, percent_femmes_passagers, percent_femmes_pietons);
}
else if(filtre_genre == 2 && filtre_type == 1){
float percent_femmes_conducteurs = (float) age_stats.nb_femmes_conducteurs / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de conducteurs femmes.\n", age_choisi, percent_femmes_conducteurs);
}
else if(filtre_genre == 2 && filtre_type == 2){
float percent_femmes_passagers = (float) age_stats.nb_femmes_passagers / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de passagers femmes.\n", age_choisi, percent_femmes_passagers);
}
else if(filtre_genre == 2 && filtre_type == 3){
float percent_femmes_pietons = (float) age_stats.nb_femmes_pietons / nb_carac_precises * 100;
printf("Chez les %d ans : %.2f%% de pietons femmes.\n", age_choisi, percent_femmes_pietons);
}
else{
printf("Les données que vous avez rentrez ne correspondent à rien.\n");
}
}
}
else{
printf("Choix invalide.\n") ;
}
printf("Voulez vous continuer ? Rentrer 1 si oui.\n");
if(scanf("%d", &restart) != 1){
printf("Saisie invalide.\n");
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f);
return;
}
} while(restart == 1);
while(liste2 != NULL){
NAge *temp = liste2;
liste2 = liste2->suivant;
free(temp);
}
fclose(f) ;
}
