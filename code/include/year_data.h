#ifndef YEAR_DATA_H
#define YEAR_DATA_H
#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20

typedef struct {
    int nbAccidents, nbIndemnes, nbMorts;
    int nbBlessesGraves, nbBlessesLegers;
} StatAnnee;
void year_data(char *nom_fichier);
#endif
