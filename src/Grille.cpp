#include "GestionnaireFichier.hpp"
#include <fstream>
#include <stdexcept>

Grille GestionnaireFichier::charger(const std::string& chemin, bool torique) {
    std::ifstream fichier(chemin);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }
    int lignes, colonnes;
    fichier >> lignes >> colonnes;
    Grille g(lignes, colonnes, torique);

    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            int val = 0;
            fichier >> val;
            if (val == 1) g.getCellule(i, j).setEtat(std::make_unique<EtatVivant>());
            else if (val == 2) g.getCellule(i, j).setEtat(std::make_unique<EtatObstacle>(false));
            else if (val == 3) g.getCellule(i, j).setEtat(std::make_unique<EtatObstacle>(true));
            else g.getCellule(i, j).setEtat(std::make_unique<EtatMort>());
        }
    }
    return g;
}

void GestionnaireFichier::sauvegarder(const std::string& chemin, const Grille& g) {
    std::ofstream fichier(chemin);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ecrire dans : " + chemin);
    }
    fichier << g.getLignes() << " " << g.getColonnes() << "\n";
    for (int i = 0; i < g.getLignes(); ++i) {
        for (int j = 0; j < g.getColonnes(); ++j) {
            fichier << g.getCellule(i, j).toInt() << (j + 1 < g.getColonnes() ? " " : "");
        }
        fichier << "\n";
    }
}