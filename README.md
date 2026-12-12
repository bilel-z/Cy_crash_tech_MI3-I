# Crash Tech — Analyse des accidents routiers

Crash Tech est un programme codé en C permettant d'analyser des données d'accidents routiers entre 2005 et 2024 à partir de fichiers CSV. Il propose trois modes de traitement permettant de consulter des statistiques par année, par âge ou de rechercher les informations relatives à un accident précis.

Réalisé par Cyrine BENMESSAOUD, Bilel ZAROUI et Pierre BESNARD.

CY Tech — préING2 — Groupe MI3-I — 2026/2027.

## Compilation

Le projet utilise un `Makefile`.

```bash
make            # Compile le programme crashTech
make clean      # Supprime les fichiers générés et le binaire
```

## Lancement

Le programme prend deux arguments : le mode de traitement souhaité et le fichier CSV à analyser.

```bash
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

Remplacer `data.csv` par le nom ou le chemin du fichier à analyser.

## Modes de traitement

### YEAR_DATA — Statistiques par année

L'utilisateur choisit une année entre 2005 et 2024. Le programme affiche :

- Le nombre total d'accidents.
- Le nombre de personnes indemnes.
- Le nombre de personnes décédées.
- Le nombre de blessés graves.
- Le nombre de blessés légers.

L'utilisateur peut consulter plusieurs années successivement et saisir `0` pour quitter.

### AGE_DATA — Statistiques par âge

L'utilisateur choisit un âge et peut consulter les statistiques selon :

- Le genre : hommes ou femmes.
- Le type de personne : conducteur, passager ou piéton.
- Une combinaison des deux critères.

Les résultats sont affichés sous forme de pourcentages.

### CRASH_DATA — Recherche d'un accident

L'utilisateur renseigne l'année et l'identifiant de collision de l'accident recherché.

Le programme affiche les véhicules impliqués, le type de trajet ainsi que les informations relatives aux personnes : âge, genre, type de personne et gravité.

## Fichiers

| Fichier | Rôle |
|---|---|
| `main.c` | Gestion des arguments et sélection du mode de traitement |
| `year_data.c/.h` | Statistiques annuelles, tableau statique et gestion des doublons |
| `age_data.c` | Statistiques par âge, calcul des pourcentages et listes chaînées |
| `prototypes.h` | Structures utilisées pour les statistiques par âge |
| `crashdata.c/.h` | Lecture des fichiers, arbre AVL, recherche des accidents et listes de véhicules et de victimes |
| `Makefile` | Compilation automatique et nettoyage |
| `README.md` | Présentation et utilisation du programme |

## Tests

Le programme a été testé sur les fichiers CSV fournis, notamment :

- `cy_crash_tech_big_sorted.csv`
- `cy_crash_tech_big_shuffled.csv`
- `cy_crash_tech_small_sorted.csv`
- `cy_crash_tech_small_shuffled.csv`
- `cy_crash_tech_small2_sorted.csv`
- `cy_crash_tech_small2_shuffled.csv`

Les trois modes ont été exécutés sur le fichier trié. Les statistiques obtenues avec YEAR_DATA pour l'année 2006 sont identiques sur les fichiers trié et mélangé.
