#include "Jeu.hpp"
#include "RegleEvolution.hpp"
#include "TestsUnitaires.hpp"
#include "VueSFML.hpp"

#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

namespace {

// Affiche l'aide des modes disponibles sur la sortie standard
void afficherAide(const char* nomProgramme) {
    std::cout << "Usage :\n"
              << "  " << nomProgramme << "                                                    Lance la simulation graphique SFML\n"
              << "  " << nomProgramme << " --test                                             Execute les tests unitaires puis quitte\n"
              << "  " << nomProgramme << " --help                                             Affiche cette aide\n"
              << "  " << nomProgramme << " <fichier_grille> --console [max_iter] [--torique]  Mode console (fichiers d'iterations)\n"
              << "  " << nomProgramme << " <fichier_grille> --gui [max_iter] [--torique]      Mode graphique SFML\n";
}

// Exécute la simulation en mode console et écrit chaque génération dans <nom_fichier>_out/iter_X.txt
int executerModeConsole(const std::string& fichierGrille, int maxIter, bool torique) {
    Jeu jeu(1, 1, torique, std::make_unique<RegleConway>());
    jeu.chargerDepuisFichier(fichierGrille, torique);

    // Prépare un dossier de sortie dédié à partir du nom du fichier d'entrée (ex: glider -> glider_out)
    fs::path cheminEntree(fichierGrille);
    std::string dossierSortie = cheminEntree.stem().string() + "_out";
    fs::create_directories(dossierSortie);

    for (int iter = 0; iter <= maxIter; ++iter) {
        std::string cheminSortie = dossierSortie + "/iter_" + std::to_string(iter) + ".txt";
        jeu.sauvegarderDansFichier(cheminSortie);

        // Arrêt anticipé si on a atteint le nombre maximal d'itérations demandé
        if (iter == maxIter) {
            break;
        }

        // Sauvegarde l'état courant avant évolution pour détecter si la grille est stable
        Grille grilleAvant = jeu.getGrille();
        jeu.prochaineGeneration();

        if (jeu.getGrille().estEgale(grilleAvant)) {
            std::cout << "Stabilite atteinte a la generation " << jeu.getGeneration() << ".\n";
            jeu.sauvegarderDansFichier(dossierSortie + "/iter_" + std::to_string(jeu.getGeneration()) + ".txt");
            break;
        }
    }

    return 0;
}

// Exécute la simulation en mode graphique SFML 3.0
int executerModeGUI(const std::string& fichierGrille, bool torique) {
    Jeu jeu(1, 1, torique, std::make_unique<RegleConway>());
    jeu.chargerDepuisFichier(fichierGrille, torique);

    VueSFML vue(jeu);
    vue.executer();
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        // Cas 1 : aucun argument -> lance la GUI sur data/initial.txt
        if (argc == 1) {
            return executerModeGUI("data/initial.txt", false);
        }

        std::string premierArg = argv[1];

        if (premierArg == "--help" || premierArg == "-h") {
            afficherAide(argv[0]);
            return 0;
        }

        if (premierArg == "--test") {
            // executerTousLesTests() renvoie un bool -> converti en code de retour shell (0 = OK, 1 = échec)
            return TestsUnitaires::executerTousLesTests() ? 0 : 1;
        }

        if (!premierArg.empty() && premierArg[0] == '-') {
            std::cerr << "Argument inconnu : " << premierArg << "\n";
            afficherAide(argv[0]);
            return 1;
        }

        // Cas 2 : <fichier_grille> suivi d'options dans n'importe quel ordre
        std::string fichierGrille = premierArg;
        std::string mode = "--gui";
        int maxIter = 100;
        bool torique = false;

        for (int i = 2; i < argc; ++i) {
            std::string arg = argv[i];

            if (arg == "--console" || arg == "--gui") {
                mode = arg;
            } else if (arg == "--torique") {
                torique = true;
            } else if (!arg.empty() && arg[0] == '-') {
                std::cerr << "Argument inconnu : " << arg << "\n";
                afficherAide(argv[0]);
                return 1;
            } else {
                // Tente de lire un entier positif ou nul pour max_iter
                size_t pos = 0;
                int valeur = std::stoi(arg, &pos);
                if (pos != arg.size() || valeur < 0) {
                    std::cerr << "Argument inconnu : " << arg << "\n";
                    afficherAide(argv[0]);
                    return 1;
                }
                maxIter = valeur;
            }
        }

        if (mode == "--console") {
            return executerModeConsole(fichierGrille, maxIter, torique);
        }
        return executerModeGUI(fichierGrille, torique);

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
}
