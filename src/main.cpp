#include "Jeu.hpp"              // Orchestration de la grille, de la règle et des générations
#include "TestsUnitaires.hpp"   // Suite de vérifications automatisées (TestsUnitaires::executerTousLesTests)
#include "VueSFML.hpp"          // Interface graphique SFML et boucle d'événements
#include <iostream>             // Pour l'affichage console (messages d'aide, erreurs, résultats)
#include <string>               // Pour analyser les arguments de la ligne de commande
#include <vector>               // Pour définir un motif initial sous forme de matrice d'entiers

namespace {
// Motif classique du "planeur" (glider) de Conway : se déplace en diagonale au fil des générations
const std::vector<std::vector<int>> MOTIF_PLANEUR = {
    {0, 1, 0},
    {0, 0, 1},
    {1, 1, 1}
};

// Affiche une aide rapide en cas d'arguments inconnus ou de demande d'aide
void afficherAide() {
    std::cout << "Usage :\n"
              << "  ./jeu_de_la_vie            Lance la simulation graphique SFML\n"
              << "  ./jeu_de_la_vie --test     Execute les tests unitaires puis quitte\n"
              << "  ./jeu_de_la_vie --help     Affiche cette aide\n";
}
} // namespace

int main(int argc, char* argv[]) {
    // 1. Si un argument est passé, vérifie s'il s'agit des tests unitaires ou de l'aide
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--test" || arg == "test") {
            // Retourne 0 si tous les tests réussissent, 1 en cas d'échec (standard Unix)
            return TestsUnitaires::executerTousLesTests() ? 0 : 1;
        }
        if (arg == "--help" || arg == "-h") {
            afficherAide();
            return 0;
        }
        std::cerr << "Argument inconnu : " << arg << "\n";
        afficherAide();
        return 1;
    }

    // 2. Sinon, initialise et lance la simulation graphique avec SFML
    try {
        const int lignes = 30;
        const int colonnes = 40;
        const bool modeTorique = true; // Rebouclage sur les bords activé

        // Crée le jeu avec RegleConway par défaut et démarre en pause pour laisser placer/observer
        Jeu jeu(lignes, colonnes, modeTorique);
        jeu.placerMotif(5, 5, MOTIF_PLANEUR);
        jeu.setPause(true); // Appuyer sur Espace dans la fenêtre pour démarrer / mettre en pause

        // Construit la vue (20 px par cellule, 0.15 s entre deux générations) et lance la boucle
        VueSFML vue(jeu, 20.f, 0.15f);
        vue.executer();
    } catch (const std::exception& e) {
        // Intercepte proprement toute exception levée (dimensions invalides, erreur d'initialisation, etc.)
        std::cerr << "Erreur fatale : " << e.what() << "\n";
        return 1;
    }

    return 0;
}