#include "Grille.hpp"
 
Grille::Grille(int l, int c, bool torique)
    : lignes(l), colonnes(c), estTorique(torique), cellules(l, std::vector<Cellule>(c)) {}
 
int Grille::compterVoisinsVivants(int x, int y) const {
    int compteur = 0;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx;
            int ny = y + dy;
            if (estTorique) {
                nx = (nx + lignes) % lignes;
                ny = (ny + colonnes) % colonnes;
                if (cellules[nx][ny].estVivante()) compteur++;
            } else {
                if (nx >= 0 && nx < lignes && ny >= 0 && ny < colonnes) {
                    if (cellules[nx][ny].estVivante()) compteur++;
                }
            }
        }
    }
    return compteur;
}
 
void Grille::appliquerRegle(const RegleEvolution& regle) {
    std::vector<std::vector<std::unique_ptr<EtatCellule>>> prochainsEtats(lignes);
    for (int i = 0; i < lignes; ++i) {
        prochainsEtats[i].resize(colonnes);
        for (int j = 0; j < colonnes; ++j) {
            int voisins = compterVoisinsVivants(i, j);
            prochainsEtats[i][j] = regle.calculerProchainEtat(cellules[i][j], voisins);
        }
    }
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            cellules[i][j].setEtat(std::move(prochainsEtats[i][j]));
        }
    }
}
 
bool Grille::estEgale(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) return false;
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            if (cellules[i][j].toInt() != autre.cellules[i][j].toInt()) return false;
        }
    }
    return true;
}
 
void Grille::placerMotif(int x, int y, const std::vector<std::vector<int>>& motif) {
    for (size_t i = 0; i < motif.size(); ++i) {
        for (size_t j = 0; j < motif[i].size(); ++j) {
            int nx = x + static_cast<int>(i);
            int ny = y + static_cast<int>(j);
            if (nx >= 0 && nx < lignes && ny >= 0 && ny < colonnes && cellules[nx][ny].estModifiable()) {
                if (motif[i][j] == 1) cellules[nx][ny].setEtat(std::make_unique<EtatVivant>());
                else cellules[nx][ny].setEtat(std::make_unique<EtatMort>());
            }
        }
    }
}
