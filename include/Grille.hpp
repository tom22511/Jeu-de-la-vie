#pragma once
#include "Cellule.hpp"
#include "RegleEvolution.hpp"
#include <vector>

class Grille {
private:
    int lignes;
    int colonnes;
    bool estTorique;
    std::vector<std::vector<Cellule>> cellules;

public:
    Grille(int lignes, int colonnes, bool torique = false);
    int getLignes() const { return lignes; }
    int getColonnes() const { return colonnes; }
    const Cellule& getCellule(int x, int y) const { return cellules[x][y]; }
    Cellule& getCellule(int x, int y) { return cellules[x][y]; }

    int compterVoisinsVivants(int x, int y) const;
    void appliquerRegle(const RegleEvolution& regle);
    bool estEgale(const Grille& autre) const;
    void placerMotif(int x, int y, const std::vector<std::vector<int>>& motif);
};