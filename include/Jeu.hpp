#pragma once // Évite les inclusions multiples du fichier d'en-tête

#include "Grille.hpp"           // Pour stocker et manipuler la grille de cellules
#include "RegleEvolution.hpp"   // Pour appliquer une règle d'évolution (ex. : RegleConway)
#include <memory>               // Pour gérer la règle via std::unique_ptr (polymorphisme)
#include <string>               // Pour les chemins de fichiers de chargement / sauvegarde
#include <vector>               // Pour passer des motifs prédéfinis (matrice d'entiers)

class Jeu {
private:
    Grille grille;                              // Grille actuelle de la simulation
    std::unique_ptr<RegleEvolution> regle;      // Règle d'évolution active (ex. : RegleConway)
    int generation;                             // Numéro de génération courant (commence à 0)
    bool enPause;                               // Indique si l'évolution automatique est en pause

public:
    // Constructeur : initialise une grille (lignes x colonnes), un mode torique et une règle
    // Utilise RegleConway par défaut si aucune règle n'est fournie
    Jeu(int lignes, int colonnes, bool torique = false,
        std::unique_ptr<RegleEvolution> regleInitiale = std::make_unique<RegleConway>());

    // Avance la simulation d'une génération (applique la règle et incrémente le compteur)
    void prochaineGeneration();

    // Réinitialise la grille avec de nouvelles dimensions / mode torique et remet le compteur à 0
    void reinitialiser(int lignes, int colonnes, bool torique = false);

    // Charge une grille depuis un fichier texte via GestionnaireFichier et remet la génération à 0
    void chargerDepuisFichier(const std::string& chemin, bool torique = false);

    // Sauvegarde la grille actuelle dans un fichier texte via GestionnaireFichier
    void sauvegarderDansFichier(const std::string& chemin) const;

    // Place un motif (ex. : planeur / glider) aux coordonnées (x, y) sur la grille courante
    void placerMotif(int x, int y, const std::vector<std::vector<int>>& motif);

    // Contrôle de l'état de pause / lecture
    void basculerPause() { enPause = !enPause; }
    void setPause(bool pause) { enPause = pause; }
    bool estEnPause() const { return enPause; }

    // Accès au numéro de génération et à la grille (lecture/écriture et lecture seule)
    int getGeneration() const { return generation; }
    Grille& getGrille() { return grille; }
    const Grille& getGrille() const { return grille; }
};