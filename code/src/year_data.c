#include "year_data.h"
#include "crashdata.h"

/* Comparaison des identifiants pour le tri. */
static int comparer(const void *a, const void *b) {
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;
    return (x > y) - (x < y);
}

static void traiter(char *nom_fichier, StatAnnee tab[]) {
    FILE *f = ouvrirFichier(nom_fichier);
    char *ligne = lireLigne(f);
    free(ligne); /* En-tete */
    size_t n = 0, capacite = 1024;
    long long *ids = malloc(capacite * sizeof(*ids));
    if (!ids) { fprintf(stderr, "Allocation impossible\n"); exit(1); }
    while ((ligne = lireLigne(f)) != NULL) {
        int annee, gravite;
        long long id;
        if (sscanf(ligne, "%d;%lld;%*[^;];%*[^;];%*[^;];%d", &annee, &id, &gravite) != 3 ||
            annee < ANNEE_MIN || annee > ANNEE_MAX || id < 0 || id >= 100000000LL || gravite < 0 || gravite > 4) {
            fprintf(stderr, "Donnees YEAR_DATA invalides : %s\n", ligne);
            exit(1);
        }
        int i = annee - ANNEE_MIN;
        switch (gravite) {
            case 1: tab[i].nbIndemnes++; break;
            case 2: tab[i].nbMorts++; break;
            case 3: tab[i].nbBlessesGraves++; break;
            case 4: tab[i].nbBlessesLegers++; break;
        }
        /* Agrandir le tableau temporaire si necessaire. */
        if (n == capacite) {
            capacite *= 2;
            long long *tmp = realloc(ids, capacite * sizeof(*ids));
            if (!tmp) { fprintf(stderr, "Allocation impossible\n"); exit(1); }
            ids = tmp;
        }
        ids[n++] = calculerIdAccident(annee, id);
        free(ligne);
    }
    fermerFichier(f);
    /* Trier pour regrouper les identifiants identiques, meme si le CSV est melange. */
    qsort(ids, n, sizeof(*ids), comparer);
    for (size_t j = 0; j < n; j++) {
        if (j == 0 || ids[j] != ids[j-1]) {
            int annee = (int)(ids[j] / 100000000LL);
            tab[annee - ANNEE_MIN].nbAccidents++;
        }
    }
    free(ids);
}

static void afficher(StatAnnee tab[], int annee) {
    StatAnnee s = tab[annee - ANNEE_MIN];
    printf("\nStatistiques de %d :\n", annee);
    printf("Nombre d'accidents : %d\nIndemnes : %d\nMorts : %d\nBlesses graves : %d\nBlesses legers : %d\n", s.nbAccidents, s.nbIndemnes, s.nbMorts, s.nbBlessesGraves, s.nbBlessesLegers);
}

void year_data(char *nom_fichier) {
    StatAnnee tab[NB_ANNEES] = {0};
    traiter(nom_fichier, tab);
    char saisie[100], reste;
    int annee;
    while (1) {
        printf("\nEntrez une annee (2005-2024), ou 0 pour quitter : ");
        if (!fgets(saisie, sizeof(saisie), stdin)) return;
        if (sscanf(saisie, "%d %c", &annee, &reste) != 1) {
            printf("Saisie invalide.\n"); continue;
        }
        if (annee == 0) return;
        if (annee < ANNEE_MIN || annee > ANNEE_MAX) printf("Annee invalide.\n");
        else afficher(tab, annee);
    }
}
