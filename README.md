# Jeu de la vie — C++17 / SFML 3

Projet de simulation du **Jeu de la vie** en C++17 et SFML 3, structuré selon les principes de la Programmation Orientée Objet.

Le programme permet de simuler l'évolution d'une grille cellulaire à partir d'un fichier d'entrée selon deux modes :

* **Mode console :** sauvegarde de chaque génération dans un dossier dédié (`<nom_fichier>_out/`).
* **Mode graphique :** affichage temps réel via SFML 3 avec contrôle de la vitesse de simulation.

---

## Principe et particularités du Jeu de la vie

Conçu par le mathématicien John Horton Conway en 1970, le Jeu de la vie est un automate cellulaire : un jeu « sans joueur » où l'évolution du système est entièrement déterminée par son état initial, sans intervention extérieure au cours de la simulation.

## Règles d'évolution

La simulation se déroule sur une grille bidimensionnelle de cellules pouvant prendre deux états : **vivante (1)** ou **morte (0)**. À chaque génération, toutes les cellules évoluent simultanément en fonction de leurs 8 voisines (voisinage de Moore : horizontal, vertical et diagonal) :

* **Naissance :** une cellule morte possédant exactement **3** voisines vivantes devient vivante à la génération suivante.
* **Survie :** une cellule vivante possédant **2** ou **3** voisines vivantes reste vivante.
* **Mort :** dans tous les autres cas, la cellule meurt ou reste morte (par isolement si elle a moins de 2 voisines vivantes, ou par surpopulation si elle en a plus de 3).

### Types de cellules et obstacles

En plus des états classiques, le projet gère des **cellules obstacles** (`EtatObstacle`) permettant de contraindre la propagation des motifs sur la grille :

| Valeur | État | Comportement lors de la simulation |
| :---: | :--- | :--- |
| **`0`** | **Cellule morte** (`EtatMort`) | Peut devenir vivante (`1`) si elle a exactement 3 voisines vivantes.
| **`1`** | **Cellule vivante** (`EtatVivant`) | Survit avec 2 ou 3 voisines vivantes, sinon meurt (`0`).
| **`2`** | **Obstacle mort** (`EtatObstacle(false)`) | Reste figé sur la grille en agissant comme une cellule mort (cellule grisée).
| **`3`** | **Obstacle vivant** (`EtatObstacle(true)`) | Reste figé sur la grille en agissant comme une cellule vivante (cellule rouge).

## Phénomènes remarquables et motifs classiques

Malgré la simplicité de ses règles, le Jeu de la vie fait émerger des comportements complexes :

* **Nature morte (*still lifes*) :** motifs qui n'évoluent plus d'une génération à l'autre (ex. *Block*, *Beehive*, *Boat*).
* **Oscillateurs (*oscillators*) :** motifs qui reviennent à leur état initial après un nombre fixe de générations (ex. *Toad* de période 2, *Pulsar* de période 3).
* **Vaisseaux (*spaceships*) :** motifs qui se déplacent à travers la grille en conservant leur forme au fil des cycles (ex. *LWSS*, *HWSS*, ou le planeur / *glider*).
* **Conditions d'arrêt :** la simulation s'interrompt automatiquement si la grille atteint un état stable (aucune évolution entre `t` et `t + 1`) ou lorsque le nombre maximal d'itérations est atteint (uniquement en console).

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
```

## Choix de conception (POO)

* **EtatCellule (`EtatVivant`, `EtatMort`, `EtatObstacle`) :** modélisation polymorphique de l'état d'une cellule.
* **Cellule :** encapsule son état courant via un pointeur intelligent (`std::unique_ptr`).
* **RegleEvolution (`RegleConway`) :** hiérarchie dédiée aux règles de transition afin de pouvoir faire évoluer les règles sans modifier la grille.
* **Grille :** gestion de la matrice 2D, du comptage des voisines et du calcul de la génération suivante.
* **Jeu :** orchestration des itérations et détection des conditions d'arrêt (grille stable ou limite d'itérations).
* **GestionnaireFichier & VueSFML :** découplage complet de la persistance fichier et du rendu graphique.

---

## Prérequis et compilation

### Dépendances

* Compilateur compatible **C++17** (`g++`)
* **SFML 3.x** (`libsfml-dev` ou installation manuelle)
* **`make`**

### Compiler et nettoyer le projet

```bash
make
```

Pour nettoyer les fichiers objets et l'exécutable :

```bash
make clean
```

---

## Utilisation

### Format du fichier d'entrée

La première ligne indique le nombre de lignes et de colonnes, suivie de la matrice initiale (`1` = vivante, `0` = morte) — exemple extrait de `data/glider.txt` :

```text
21 21
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 1 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

### Lancer en mode console

```bash
./jeu_de_la_vie data/glider.txt --console 5
```

5 pour le nombre d'itérations, changement au choix.\n
Les grilles générées sont enregistrées dans le dossier `glider_out/`.


### Supprimer les fichiers d'itérations

```bash
rm -rf *_out
```

Cela permet de supprimer les anciens fichiers d'itérations pour éviter qu'il en reste des obsolètes quand on réduit le nombre d'itérations ou qu'on change de motif. 

### Lancer en mode graphique (SFML)

```bash
./jeu_de_la_vie data/glider.txt --gui 100 --torique
```

* Le paramètre numérique correspond au délai / cadence de simulation.
* L'option `--torique` active les bords rebouclés.

### Exécuter les tests unitaires

```bash
./jeu_de_la_vie --test
```

---

## Motifs classiques prêts à tester

On peut copier l'un de ces motifs dans le fichier glider.txt puis le lancer avec `./jeu_de_la_vie data/glider.txt --gui 100 --torique`.

### Nature morte (*Still lifes*)

* **Block** :
  <br>
  <img src="image/nature_morte/Block.png" alt="Block" width="140" />

  ```text
  21 21
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  ```

* **Beehive** :
  <br>
  <img src="image/nature_morte/Beehive.png" alt="Beehive" width="160" />

  ```text
  21 21
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 1 0 0 1 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  ```

* **Boat** :
  <br>
  <img src="image/nature_morte/Boat.png" alt="Boat" width="150" />

  ```text
  21 21
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 1 0 1 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  ```
  

### Oscillateur (*Oscillators*)

* **Toad (période 2)** :
  <br>
  <img src="image/oscillateur/Toad.gif" alt="Toad" width="160" />

```text
21 21
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 1 1 1 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 1 1 1 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  ```

* **Pulsar (période 3)** :
  <br>
  <img src="image/oscillateur/Pulsar.gif" alt="Pulsar" width="240" />

```text
21 21
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 1 1 1 0 0 0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 1 0 0 0 0 1 0 1 0 0 0 0 1 0 0 0 0
0 0 0 0 1 0 0 0 0 1 0 1 0 0 0 0 1 0 0 0 0
0 0 0 0 1 0 0 0 0 1 0 1 0 0 0 0 1 0 0 0 0
0 0 0 0 0 0 1 1 1 0 0 0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 1 1 1 0 0 0 1 1 1 0 0 0 0 0 0
0 0 0 0 1 0 0 0 0 1 0 1 0 0 0 0 1 0 0 0 0
0 0 0 0 1 0 0 0 0 1 0 1 0 0 0 0 1 0 0 0 0
0 0 0 0 1 0 0 0 0 1 0 1 0 0 0 0 1 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 1 1 1 0 0 0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```


### Vaisseau (*Spaceships*)

* **Lightweight spaceship (LWSS)** :
  <br>
  <img src="image/vaisseau/LWSS.gif" alt="LWSS" width="180" />

```text
21 21
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 1 1 1 1 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 1 1 0 1 1 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  ```

* **Heavyweight spaceship (HWSS)** :
  <br>
  <img src="image/vaisseau/HWSS.gif" alt="HWSS" width="200" />

 ```text
21 21
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 1 1 0 0 0 0 0 0 0 0 0 
0 0 0 0 0 0 1 1 1 1 0 1 1 0 0 0 0 0 0 0 0
0 0 0 0 0 0 1 1 1 1 1 1 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 1 1 1 1 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  ```
