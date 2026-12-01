#include "Grille.hpp" // Inclut la déclaration de la classe Grille, Cellule, RegleEvolution et std::vector

// Constructeur : initialise les dimensions, le mode torique et la matrice 2D de "l" lignes par "c" colonnes
Grille::Grille(int l, int c, bool torique)
    : lignes(l), colonnes(c), estTorique(torique), cellules(l, std::vector<Cellule>(c)) {}

int Grille::compterVoisinsVivants(int x, int y) const {
    int compteur = 0;

    // Parcourt les 8 cases adjacentes autour de (x, y) : décalages dx et dy dans [-1, 0, 1]
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue; // Ignore la cellule centrale elle-même

            int nx = x + dx;
            int ny = y + dy;

            if (estTorique) {
                // Reboucle sur les bords opposés (ex. : -1 devient lignes - 1, lignes devient 0)
                nx = (nx + lignes) % lignes;
                ny = (ny + colonnes) % colonnes;
                if (cellules[nx][ny].estVivante()) compteur++;
            } else {
                // Hors grille : ne compte pas de voisins au-delà des bords
                if (nx >= 0 && nx < lignes && ny >= 0 && ny < colonnes) {
                    if (cellules[nx][ny].estVivante()) compteur++;
                }
            }
        }
    }
    return compteur;
}

void Grille::appliquerRegle(const RegleEvolution& regle) {
    // Calcule d'abord tous les prochains états dans une matrice temporaire afin que toute la génération
    // évolue simultanément (sans écraser les voisins encore lus par d'autres cellules)
    std::vector<std::vector<std::unique_ptr<EtatCellule>>> prochainsEtats(lignes);
    for (int i = 0; i < lignes; ++i) {
        prochainsEtats[i].resize(colonnes);
        for (int j = 0; j < colonnes; ++j) {
            int voisins = compterVoisinsVivants(i, j);
            prochainsEtats[i][j] = regle.calculerProchainEtat(cellules[i][j], voisins);
        }
    }

    // Applique ensuite chaque nouvel état à la grille réelle par déplacement (std::move)
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            cellules[i][j].setEtat(std::move(prochainsEtats[i][j]));
        }
    }
}

bool Grille::estEgale(const Grille& autre) const {
    // Deux grilles de tailles différentes ne peuvent pas être égales
    if (lignes != autre.lignes || colonnes != autre.colonnes) return false;

    // Compare case par case la représentation entière de l'état de chaque cellule
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            if (cellules[i][j].toInt() != autre.cellules[i][j].toInt()) return false;
        }
    }
    return true;
}

void Grille::placerMotif(int x, int y, const std::vector<std::vector<int>>& motif) {
    // Copie un motif (matrice d'entiers, ex. : 1 = vivant, 0 = mort) à partir de la position (x, y)
    for (size_t i = 0; i < motif.size(); ++i) {
        for (size_t j = 0; j < motif[i].size(); ++j) {
            int nx = x + static_cast<int>(i);
            int ny = y + static_cast<int>(j);

            // Vérifie que la cible est dans la grille et que la cellule peut être modifiée
            if (nx >= 0 && nx < lignes && ny >= 0 && ny < colonnes && cellules[nx][ny].estModifiable()) {
                if (motif[i][j] == 1) cellules[nx][ny].setEtat(std::make_unique<EtatVivant>());
                else cellules[nx][ny].setEtat(std::make_unique<EtatMort>());
            }
        }
    }
}
