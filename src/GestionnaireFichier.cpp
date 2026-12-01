#include "GestionnaireFichier.hpp" // Inclut la déclaration de la classe GestionnaireFichier et de Grille
#include <fstream> // Pour lire (std::ifstream) et écrire (std::ofstream) des fichiers sur le disque
#include <stdexcept> // Pour lancer des exceptions standard (std::runtime_error) en cas d'erreur d'E/S

Grille GestionnaireFichier::charger(const std::string& chemin, bool torique) {
    // Ouvre le fichier en lecture
    std::ifstream fichier(chemin);
    if (!fichier.is_open()) {
        // Lève une exception explicite si le fichier n'existe pas ou est inaccessible
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    // Lit d'abord les dimensions de la grille (nombre de lignes puis de colonnes)
    int lignes, colonnes;
    fichier >> lignes >> colonnes;

    // Construit la grille avec les dimensions lues et le mode torique demandé
    Grille g(lignes, colonnes, torique);

    // Parcourt chaque case (i = ligne, j = colonne) pour affecter l'état correspondant à la valeur lue
    for (int i = 0; i < lignes; ++i) {
        for (int j = 0; j < colonnes; ++j) {
            int val = 0;
            fichier >> val;
            if (val == 1) g.getCellule(i, j).setEtat(std::make_unique<EtatVivant>()); // Cellule vivante
            else if (val == 2) g.getCellule(i, j).setEtat(std::make_unique<EtatObstacle>(false)); // Obstacle non modifiable (ex. : false = verrouillé)
            else if (val == 3) g.getCellule(i, j).setEtat(std::make_unique<EtatObstacle>(true)); // Obstacle modifiable (ex. : true = déverrouillé)
            else g.getCellule(i, j).setEtat(std::make_unique<EtatMort>()); // Par défaut (0 ou autre) : cellule morte
        }
    }

    // Retourne la grille initialisée (déplacement / RVO en C++17)
    return g;
}

void GestionnaireFichier::sauvegarder(const std::string& chemin, const Grille& g) {
    // Ouvre (ou crée/écrase) le fichier en écriture
    std::ofstream fichier(chemin);
    if (!fichier.is_open()) {
        // Lève une exception si l'ouverture en écriture échoue (dossier inexistant, droits insuffisants, etc.)
        throw std::runtime_error("Impossible d'ecrire dans : " + chemin);
    }

    // Écrit d'abord les dimensions de la grille sur la première ligne
    fichier << g.getLignes() << " " << g.getColonnes() << "\n";

    // Écrit la matrice des états sous forme d'entiers séparés par des espaces, ligne par ligne
    for (int i = 0; i < g.getLignes(); ++i) {
        for (int j = 0; j < g.getColonnes(); ++j) {
            fichier << g.getCellule(i, j).toInt() << (j + 1 < g.getColonnes() ? " " : "");
        }
        fichier << "\n";
    }
}
