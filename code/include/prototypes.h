#ifndef PROTOTYPES.H 
#define PROTOTYPES.H 
#include <stdio.h>
#include <stdlib.h>
typedef struct NAccident{ // structure qui représente un accident/victime (utilisé dans age_data.h)
int age ;
int type_de_personnes ;
int genre ;
struct NAccident *suivant ;
} NAccident ;
typedef struct NAge{ // structure qui représente un âge des victimes d'accidents et qui contient les caractéristiques des victimes de cet âge
int age ;
int nb_personnes ;
int nb_femmes ;
int nb_hommes ;
int nb_conducteurs ;
int nb_passagers ;
int nb_pietons ;
int nb_hommes_conducteurs;
int nb_hommes_passagers;
int nb_hommes_pietons;
int nb_femmes_conducteurs;
int nb_femmes_passagers;
int nb_femmes_pietons;
struct NAge *suivant ;
} NAge ;

#endif
