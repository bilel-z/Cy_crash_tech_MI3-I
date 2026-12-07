#include <crashdata.c>

//fonction d'ouverture de fichier
FILE* ouvrirFichier(char* nom_fichier) {

    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        exit(101);
    }
    return fichier;
}

//fonction de fermeture de fichier
void fermerFichier(FILE* fichier){
    if(fclose(fichier) != 0){
        exit(102);
    }
}

int estVide(char *s) {
    return (s == NULL || strcmp(s, "-") == 0);
}

//fonction utilitaire permettant de lire une ligne complète d'un fichier peu importe sa longueur

char* lireLigne(FILE* fichier) {
    unsigned int capacite = 256;
    char* buffer = malloc(capacite);
    if (buffer == NULL) {
        return NULL;
    }

    unsigned int position = 0;
    int c;
    //lecture caractère par caractère jusqu'à la fin de la ligne ou du fichier : si buffer plein on realloue le double
    while ((c = fgetc(fichier)) != EOF) {
        if (position >= capacite - 1) {
            capacite *= 2;
            char* tmp = realloc(buffer, capacite);
            if (tmp == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = tmp;
        }
        if (c == '\n')
            break;

        buffer[position++] = c;
    }
    //si on arrive a eof sans avoir lu un seul caractere
    if (position == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }
    buffer[position] = '\0';
    return buffer;
}

/* ---------- Utilitaires AVL ---------- */

static int max(int a, int b) { return a > b ? a : b; }
static int min(int a, int b) { return a < b ? a : b; }

 avl_crash* creerNoeud(long long id_accident) {
    avl_crash* n = malloc(sizeof(avl_crash));
    if (n == NULL) exit(103);
    n->id_accident = id_accident;
    n->equilibre = 0;
    n->pGauche = NULL;
    n->pDroit = NULL;
    n->pListeVehicules = NULL;
    return n;
}

avl_crash* rotationGauche(avl_crash* a) {
    avl_crash* pivot = a->pDroit;
    int eq_a = a->equilibre, eq_p = pivot->equilibre;
    a->pDroit = pivot->pGauche;
    pivot->pGauche = a;
    a->equilibre = eq_a - max(eq_p, 0) - 1;
    pivot->equilibre = min(min(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);
    return pivot;
}

avl_crash* rotationDroite(avl_crash* a) {
    avl_crash* pivot = a->pGauche;
    int eq_a = a->equilibre, eq_p = pivot->equilibre;
    a->pGauche = pivot->pDroit;
    pivot->pDroit = a;
    a->equilibre = eq_a - min(eq_p, 0) + 1;
    pivot->equilibre = max(max(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);
    return pivot;
}

 avl_crash* doubleRotationGauche(avl_crash* a) {
    a->pDroit = rotationDroite(a->pDroit);
    return rotationGauche(a);
}

avl_crash* doubleRotationDroite(avl_crash* a) {
    a->pGauche = rotationGauche(a->pGauche);
    return rotationDroite(a);
}

avl_crash* equilibrerAVL(avl_crash* a) {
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

/* h = variation de hauteur apres insertion */
static avl_crash* insererAVL(avl_crash* a, long long id_accident, int* h) {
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

avl_crash* rechercherAccident(avl_crash* racine, long long id_accident) {
    while (racine != NULL) {
        if (id_accident == racine->id_accident) return racine;
        racine = (id_accident < racine->id_accident) ? racine->pGauche : racine->pDroit;
    }
    return NULL;
}

long long calculerIdAccident(int annee, long long collision_id) {
    return (long long)annee * 100000000LL + collision_id;
}
vehicule*TrouverouAjoutervehicule(avl_crash*acc,char*id_veh,int purpose){
  vehicule*v=acc->pListeVehicules;
  while (v!=NULL){
    if(strcmp(id_veh,v->vehicule)==0){
      if(v->purpose<=0 && purpose>=0){
        v->purpose=purpose;
        }
      return v;
      v=v->pnext
    }
  v=malloc(sizeof(vehicule));
  if (v==NULL)
    exit(3);
  }
  strncpy(id_veh,v->vehicule,sizeof(vehicule));
  v->vehicule[sizeof(v->vehicule)]='/0';
  v->pListevictimes=NULL;
  v->purpose=purpose;
  v->pNext=acc->pListeVehicules;
  acc->pListeVehicules=v;
  return v;
}
  void AjouterVictime(vehicule*v,int type,int genre,int age, int gravité){
  victime*n=malloc(sizeof(victime));
  if (n==NULL){
    exit(4);
  }
  n->type=type;
  n->genre=genre;
  n->age=age;
  n->gravité=gravité;
  n->pNext=v->pListeVictimes;
  v->pListeVictimes=n;
  }
