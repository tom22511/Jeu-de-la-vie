#include "Jeu.hpp"              // Inclut la déclaration de la classe Jeu
#include "GestionnaireFichier.hpp" // Inclut charger() et sauvegarder()
#include <stdexcept>            // Pour valider les arguments (dimensions, règle non nulle)

Jeu::Jeu(int lignes, int colonnes, bool torique, std::unique_ptr<RegleEvolution> regleInitiale)
    : grille(lignes, colonnes, torique), // Construit la grille initiale
      regle(std::move(regleInitiale)),   // Prend possession de la règle d'évolution
      generation(0),                     // Démarre à la génération 0
      enPause(false) {                   // Démarre en mode actif par défaut
    // Sécurise l'objet : une règle d'évolution est indispensable pour calculer la suite
    if (!regle) {
        throw std::invalid_argument("La regle d'evolution ne peut pas etre nulle.");
    }
}

void Jeu::prochaineGeneration() {
    // Applique la règle active de façon synchrone sur toute la grille
    grille.appliquerRegle(*regle);
    // Incrémente le compteur uniquement après le calcul réussi de la nouvelle génération
    ++generation;
}

void Jeu::reinitialiser(int lignes, int colonnes, bool torique) {
    // Remplace la grille par une grille vierge et remet la chronologie à zéro
    grille = Grille(lignes, colonnes, torique);
    generation = 0;
}

void Jeu::chargerDepuisFichier(const std::string& chemin, bool torique) {
    // Délègue la lecture et la construction de la grille à GestionnaireFichier
    grille = GestionnaireFichier::charger(chemin, torique);
    // Une nouvelle grille chargée correspond à l'état initial (génération 0)
    generation = 0;
}

void Jeu::sauvegarderDansFichier(const std::string& chemin) const {
    // Délègue l'écriture sur disque en lecture seule ("const") sur la grille courante
    GestionnaireFichier::sauvegarder(chemin, grille);
}

void Jeu::placerMotif(int x, int y, const std::vector<std::vector<int>>& motif) {
    // Insère le motif sur la grille en respectant les limites et les cellules non modifiables
    grille.placerMotif(x, y, motif);
}