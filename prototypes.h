#ifndef PROTOTYPES.H 
#define PROTOTYPES.H 
#include <stdio.h>
#include <stdlib.h>
typedef struct { //structure probablement impertinente
int year ;
int collision_id ;
char *vehicule_id ;
int location ;
int user_type ;
int severity ;
int gender ;
int birth_year ;
int purpose ;
} accident ;
typedef struct NAccident{ // structure potentiel pour age_data.h 
int age ;
int type_de_personnes ;
int genre ;
struct NAccident *suivant ;
} NAccident ;
