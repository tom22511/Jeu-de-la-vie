# Jeu de la vie — C++17 / SFML 3

Projet de simulation du **Jeu de la vie** en C++17 et SFML 3, structuré selon les principes de la Programmation Orientée Objet.

Le programme permet de simuler l'évolution d'une grille cellulaire à partir d'un fichier d'entrée selon deux modes :

- **Mode console :** sauvegarde de chaque génération dans un dossier dédié (`<nom_fichier>_out/`).
- **Mode graphique :** affichage temps réel via SFML 3 avec contrôle de la vitesse de simulation.

---

## Principe et particularités du Jeu de la vie

Conçu par le mathématicien John Horton Conway en 1970, le Jeu de la vie est un automate cellulaire : un jeu « sans joueur » où l'évolution du système est entièrement déterminée par son état initial, sans intervention extérieure au cours de la simulation.

## Règles d'évolution

La simulation se déroule sur une grille bidimensionnelle de cellules. À chaque génération, toutes les cellules évoluent simultanément en fonction de leurs 8 voisines (voisinage de Moore : horizontal, vertical et diagonal) :

- **Naissance :** une cellule morte possédant exactement **3** voisines vivantes devient vivante à la génération suivante.
- **Survie :** une cellule vivante possédant **2** ou **3** voisines vivantes reste vivante.
- **Mort :** dans tous les autres cas, la cellule meurt ou reste morte (par isolement si elle a moins de 2 voisines vivantes, ou par surpopulation si elle en a plus de 3).

### Types de cellules et obstacles

En plus des états classiques, le projet gère des **cellules obstacles** (`EtatObstacle`) permettant de contraindre la propagation des motifs sur la grille :

| Valeur | État | Comportement lors de la simulation | Modifiable (placement de motifs / interaction) |
| :---: | :--- | :--- | :---: |
| **`0`** | **Cellule morte** (`EtatMort`) | Peut devenir vivante (`1`) si elle a exactement 3 voisines vivantes. | Oui |
| **`1`** | **Cellule vivante** (`EtatVivant`) | Survit avec 2 ou 3 voisines vivantes, sinon meurt (`0`). | Oui |
| **`2`** | **Obstacle verrouillé** (`EtatObstacle(false)`) | Reste figé en permanence (ne naît pas, ne meurt pas et n'est pas compté comme cellule vivante). | Non |
| **`3`** | **Obstacle modifiable** (`EtatObstacle(true)`) | Reste figé au fil des générations, mais peut être écrasé lors du placement d'un motif ou d'une édition. | Oui |

## Phénomènes remarquables et motifs classiques

Malgré la simplicité de ses règles, le Jeu de la vie fait émerger des comportements complexes :

- **Nature morte (*still lifes*) :** motifs qui n'évoluent plus d'une génération à l'autre (ex. *Block*, *Beehive*, *Boat*).
- **Oscillateurs (*oscillators*) :** motifs qui reviennent à leur état initial après un nombre fixe de générations (ex. *Toad* de période 2, *Pulsar* de période 3).
- **Vaisseaux (*spaceships*) :** motifs qui se déplacent à travers la grille en conservant leur forme au fil des cycles (ex. *LWSS*, *HWSS*, ou le planeur / *glider*).
- **Conditions d'arrêt :** la simulation s'interrompt automatiquement si la grille atteint un état stable (aucune évolution entre `t` et `t + 1`) ou lorsque le nombre maximal d'itérations est atteint.

---

## Architecture du projet

Le code est organisé de manière à séparer la logique métier, l'affichage graphique et la gestion des fichiers :

```text
.
├── data/                    # Fichiers texte décrivant les grilles initiales
│   └── glider.txt
├── image/                   # Illustrations des motifs classiques
│   ├── nature_morte/
│   │   ├── Beehive.png
│   │   ├── Block.png
│   │   └── Boat.png
│   ├── oscillateur/
│   │   ├── Pulsar.gif
│   │   └── Toad.gif
│   └── vaisseau/
│       ├── HWSS.gif
│       └── LWSS.gif
├── include/                 # Fichiers d'en-tête (.hpp)
│   ├── Cellule.hpp
│   ├── EtatCellule.hpp
│   ├── GestionnaireFichier.hpp
│   ├── Grille.hpp
│   ├── Jeu.hpp
│   ├── RegleEvolution.hpp
│   ├── TestsUnitaires.hpp
│   └── VueSFML.hpp
├── src/                     # Fichiers sources (.cpp)
│   ├── Cellule.cpp
│   ├── EtatCellule.cpp
│   ├── GestionnaireFichier.cpp
│   ├── Grille.cpp
│   ├── Jeu.cpp
│   ├── RegleEvolution.cpp
│   ├── TestsUnitaires.cpp
│   ├── VueSFML.cpp
│   └── main.cpp
├── .gitignore               # Fichiers ignorés par Git
├── Makefile                 # Compilation et nettoyage du projet
└── README.md                # Documentation du projet
