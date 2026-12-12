#include "crashdata.h"


void error(int code) {
    fprintf(stderr, "Erreur %d\n", code);
    exit(code);
}

/*  Fichiers  */

FILE *ouvrirFichier(char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        error(101);
    }
    return fichier;
}

void fermerFichier(FILE *fichier) {
    if (fclose(fichier) != 0) {
        error(102);
    }
}

int estVide(char *s) {
    return (s == NULL || strcmp(s, "-") == 0);
}

/* Lit une ligne complète, quelle que soit sa longueur */
char *lireLigne(FILE *fichier) {
    unsigned int capacite = 256;
    char *buffer = malloc(capacite);
    if (buffer == NULL) {
        error(103);
    }

    unsigned int position = 0;
    int c;
    while ((c = fgetc(fichier)) != EOF) {
        if (position >= capacite - 1) {
            capacite *= 2;
            char *tmp = realloc(buffer, capacite);
            if (tmp == NULL) {
                free(buffer);
                error(103);
            }
            buffer = tmp;
        }
        if (c == '\n')
            break;
        buffer[position++] = (char)c;
    }
    if (position == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }
    buffer[position] = '\0';
    return buffer;
}

int lireEntier(long long *val) {
    int c;

    if (scanf("%lld", val) != 1) {
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }

    c = getchar();
    if (c == '\n' || c == EOF) return 1;

    while (c != '\n' && c != EOF) c = getchar();
    return 0;
}
/*Utilitaires AVL */

static int max(int a, int b) { return a > b ? a : b; }
static int min(int a, int b) { return a < b ? a : b; }

avl_crash *creerNoeud(long long id_accident) {
    avl_crash *n = malloc(sizeof(avl_crash));
    if (n == NULL) error(104);
    n->id_accident = id_accident;
    n->equilibre = 0;
    n->pGauche = NULL;
    n->pDroit = NULL;
    n->pListeVehicules = NULL;
    return n;
}

avl_crash *rotationGauche(avl_crash *a) {
    avl_crash *pivot = a->pDroit;
    int eq_a = a->equilibre, eq_p = pivot->equilibre;
    a->pDroit = pivot->pGauche;
    pivot->pGauche = a;
    a->equilibre = eq_a - max(eq_p, 0) - 1;
    pivot->equilibre = min(min(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);
    return pivot;
}

avl_crash *rotationDroite(avl_crash *a) {
    avl_crash *pivot = a->pGauche;
    int eq_a = a->equilibre, eq_p = pivot->equilibre;
    a->pGauche = pivot->pDroit;
    pivot->pDroit = a;
    a->equilibre = eq_a - min(eq_p, 0) + 1;
    pivot->equilibre = max(max(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);
    return pivot;
}

avl_crash *doubleRotationGauche(avl_crash *a) {
    a->pDroit = rotationDroite(a->pDroit);
    return rotationGauche(a);
}

avl_crash *doubleRotationDroite(avl_crash *a) {
    a->pGauche = rotationGauche(a->pGauche);
    return rotationDroite(a);
}

avl_crash *equilibrerAVL(avl_crash *a) {
    if (a->equilibre >= 2) {
        if (a->pDroit->equilibre >= 0) return rotationGauche(a);
        return doubleRotationGauche(a);
    }
    if (a->equilibre <= -2) {
        if (a->pGauche->equilibre <= 0) return rotationDroite(a);
        return doubleRotationDroite(a);
    }
    return a;
}

/* h = variation de hauteur après insertion */
 avl_crash *insererAVL(avl_crash *a, long long id_accident, int *h) {
    if (a == NULL) {
        *h = 1;
        return creerNoeud(id_accident);
    }
    if (id_accident < a->id_accident) {
        a->pGauche = insererAVL(a->pGauche, id_accident, h);
        *h = -*h;
    } else if (id_accident > a->id_accident) {
        a->pDroit = insererAVL(a->pDroit, id_accident, h);
    } else {
        *h = 0;
        return a;
    }
    if (*h != 0) {
        a->equilibre += *h;
        a = equilibrerAVL(a);
        *h = (a->equilibre == 0) ? 0 : 1;
    }
    return a;
}

avl_crash *rechercherAccident(avl_crash *racine, long long id_accident) {
    while (racine != NULL) {
        if (id_accident == racine->id_accident) return racine;
        racine = (id_accident < racine->id_accident) ? racine->pGauche : racine->pDroit;
    }
    return NULL;
}

long long calculerIdAccident(int annee, long long collision_id) {
    return (long long)annee * 100000000LL + collision_id;
}

/*  Véhicules et victimes */

vehicule *TrouverOuAjouterVehicule(avl_crash *acc, char *id_veh, int purpose) {
    for (vehicule *v = acc->pListeVehicules; v != NULL; v = v->pnext) {
        if (strncmp(id_veh, v->vehicule, sizeof(v->vehicule) - 1) == 0) {
            if (v->purpose <= 0 && purpose >= 0) {
                v->purpose = purpose;
            }
            return v;
        }
    }
    vehicule *v = malloc(sizeof(vehicule));
    if (v == NULL) error(105);
    strncpy(v->vehicule, id_veh, sizeof(v->vehicule) - 1);
    v->vehicule[sizeof(v->vehicule) - 1] = '\0';
    v->pListeVictimes = NULL;
    v->purpose = purpose;
    v->pnext = acc->pListeVehicules;
    acc->pListeVehicules = v;
    return v;
}

void ajouterVictime(vehicule *v, int type, int genre, int age, int gravite) {
    victime *n = malloc(sizeof(victime));
    if (n == NULL) error(106);
    n->type = type;
    n->genre = genre;
    n->age = age;
    n->gravite = gravite;
    n->pnext = v->pListeVictimes;
    v->pListeVictimes = n;
}

/*Chargement */

avl_crash *chargerCrashData(char *nom_fichier) {
    FILE *f = ouvrirFichier(nom_fichier);
    avl_crash *racine = NULL;
    char *ligne;

    /* On ignore la ligne d'en-tête */
    ligne = lireLigne(f);
    free(ligne);

    while ((ligne = lireLigne(f)) != NULL) {
        ligne[strcspn(ligne, "\r\n")] = '\0';

        if (ligne[0] == '\0') {          /* ligne vide : on saute */
            free(ligne);
            continue;
        }

        char *year      = strtok(ligne, SEP);
        char *collision = strtok(NULL, SEP);
        char *veh       = strtok(NULL, SEP);
        char *location  = strtok(NULL, SEP);
        char *user_type = strtok(NULL, SEP);
        char *severity  = strtok(NULL, SEP);
        char *gender    = strtok(NULL, SEP);
        char *birth     = strtok(NULL, SEP);
        char *purpose   = strtok(NULL, SEP);

        /* S'il manque une colonne */
        if (!year || !collision || !veh || !location || !user_type ||
            !severity || !gender || !birth || !purpose) {
            free(ligne);
            libererAVL(racine);
            fermerFichier(f);
            error(104);
            return NULL;
        }

        int annee = atoi(year);
        long long id_accident = calculerIdAccident(annee, atoll(collision));

        avl_crash *acc = rechercherAccident(racine, id_accident);
        if (acc == NULL) {
            int h = 0;
            racine = insererAVL(racine, id_accident, &h);
            acc = rechercherAccident(racine, id_accident);
        }

        int naissance = atoi(birth);
        int age =(naissance<=0)? -1: annee-naissance;

        vehicule *v = TrouverOuAjouterVehicule(acc, veh, atoi(purpose));
        ajouterVictime(v, atoi(user_type), atoi(gender), age, atoi(severity));

        free(ligne);
    }

    fermerFichier(f);
    return racine;
}

/*Affichage et libération */

void afficherAccident(avl_crash *a) {
    if (a == NULL) {
        printf("Aucun accident ne correspond à la recherche.\n");
        return;
    }
    printf("Accident %lld\n", a->id_accident);
    for (vehicule *v = a->pListeVehicules; v != NULL; v = v->pnext) {
        printf("Vehicule %s (purpose: %d)\n", v->vehicule, v->purpose);
        if (v->pListeVictimes == NULL) {
            printf("  Aucune victime\n");
        }
        for (victime *x = v->pListeVictimes; x != NULL; x = x->pnext) {
            printf("  Victime: age %d genre %d type %d gravite %d\n",
                   x->age, x->genre, x->type, x->gravite);
        }
    }
}

void libererAVL(avl_crash *r) {
    if (r == NULL) {
        return;
    }
    libererAVL(r->pGauche);
    libererAVL(r->pDroit);

    vehicule *v = r->pListeVehicules;
    while (v != NULL) {
        victime *x = v->pListeVictimes;
        while (x != NULL) {
            victime *t = x->pnext;
            free(x);
            x = t;
        }
        vehicule *tv = v->pnext;
        free(v);
        v = tv;
    }
    free(r);
}
