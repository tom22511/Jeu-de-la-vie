#pragma once // Évite d'inclure ce fichier plusieurs fois lors de la compilation
#include "Cellule.hpp" // Pour stocker des objets Cellule dans la grille
#include "RegleEvolution.hpp" // Pour appliquer les règles d'évolution aux cellules
#include <vector> // Pour utiliser std::vector (tableau dynamique 2D)

class Grille {
private:
    int lignes; // Nombre de lignes de la grille
    int colonnes; // Nombre de colonnes de la grille
    bool estTorique; // Si true, les bords se rejoignent (effet "tore" / boucle sur les bords)
    std::vector<std::vector<Cellule>> cellules; // Grille 2D contenant toutes les cellules

public:
    // Constructeur : initialise une grille de taille "lignes x colonnes" (non torique par défaut)
    Grille(int lignes, int colonnes, bool torique = false);

    // Accesseurs en lecture seule ("const") pour connaître les dimensions de la grille
    int getLignes() const { return lignes; }
    int getColonnes() const { return colonnes; }

    // Accès à une cellule en lecture seule (sur une Grille constante)
    const Cellule& getCellule(int x, int y) const { return cellules[x][y]; }

    // Accès à une cellule en lecture/écriture (pour modifier son état si besoin)
    Cellule& getCellule(int x, int y) { return cellules[x][y]; }

    // Compte le nombre de voisins vivants autour de la position (x, y)
    int compterVoisinsVivants(int x, int y) const;

    // Calcule et applique la génération suivante selon la règle donnée
    void appliquerRegle(const RegleEvolution& regle);

    // Compare deux grilles pour savoir si elles ont le même contenu/état
    bool estEgale(const Grille& autre) const;

    // Insère un motif prédéfini (ex. : planeur / glider) à partir des coordonnées (x, y)
    void placerMotif(int x, int y, const std::vector<std::vector<int>>& motif);
};