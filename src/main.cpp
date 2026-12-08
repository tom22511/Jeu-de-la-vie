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

// Affiche l'aide des modes d'exécution disponibles sur la sortie standard
void afficherAide(const char* nomProgramme) {
    std::cout << "Commandes :\n"
              << "  " << nomProgramme << "                                                    Lance la simulation graphique SFML\n"
              << "  " << nomProgramme << " --test                                             Execute les tests unitaires puis quitte\n"
              << "  " << nomProgramme << " --help                                             Affiche cette aide\n"
              << "  " << nomProgramme << " <fichier_grille> --console [max_iter] [--torique]  Mode console (fichiers d'iterations)\n"
              << "  " << nomProgramme << " <fichier_grille> --gui [max_iter] [--torique]      Mode graphique SFML\n";
}

// Exécute la simulation en mode console et écrit chaque génération dans <nom_fichier>_out/iter_X.txt
int executerModeConsole(const std::string& fichierGrille, int maxIter, bool torique) {
    // Initialise une instance Jeu temporaire (1x1) avec la règle de Conway et le mode bord demandé
    Jeu jeu(1, 1, torique, std::make_unique<RegleConway>());
    // Charge la grille initiale depuis le fichier d'entrée (remet le compteur de génération à 0)
    jeu.chargerDepuisFichier(fichierGrille, torique);

    // Extrait le chemin du fichier d'entrée pour en déduire le nom du dossier de sortie
    fs::path cheminEntree(fichierGrille);
    // Construit le nom du dossier cible sans extension (ex. : "data/glider.txt" -> "glider_out")
    std::string dossierSortie = cheminEntree.stem().string() + "_out";
    // Supprime l'ancien dossier et ses fichiers résiduels s'il existe déjà
    if (fs::exists(dossierSortie)) {
        fs::remove_all(dossierSortie);
    }
    // Crée un dossier de sortie vide prêt à recevoir les nouvelles itérations
    fs::create_directories(dossierSortie);

    // Boucle de simulation de l'itération 0 jusqu'à maxIter inclus
    for (int iter = 0; iter <= maxIter; ++iter) {
        // Compose le chemin du fichier de sortie pour l'itération courante (ex. : glider_out/iter_0.txt)
        std::string cheminSortie = dossierSortie + "/iter_" + std::to_string(iter) + ".txt";
        // Écrit l'état actuel de la grille sur le disque
        jeu.sauvegarderDansFichier(cheminSortie);

        // Arrête la boucle si le nombre maximal d'itérations demandé est atteint
        if (iter == maxIter) {
            break;
        }

        // Copie la grille avant évolution afin de comparer l'état avant/après
        Grille grilleAvant = jeu.getGrille();
        // Calcule la génération suivante et incrémente le compteur de génération
        jeu.prochaineGeneration();

        // Vérifie si la grille n'a pas changé entre deux générations consécutives (état stable)
        if (jeu.getGrille().estEgale(grilleAvant)) {
            // Informe l'utilisateur dans la console de la génération où la stabilité est détectée
            std::cout << "Stabilite atteinte a la generation " << jeu.getGeneration() << ".\n";
            // Enregistre la génération stable atteinte puis quitte la boucle prématurément
            jeu.sauvegarderDansFichier(dossierSortie + "/iter_" + std::to_string(jeu.getGeneration()) + ".txt");
            break;
        }
    }

    // Retourne 0 pour indiquer une exécution normale
    return 0;
}

// Exécute la simulation en mode graphique SFML
int executerModeGUI(const std::string& fichierGrille, bool torique) {
    // Initialise la simulation avec la règle de Conway et charge la grille de départ
    Jeu jeu(1, 1, torique, std::make_unique<RegleConway>());
    jeu.chargerDepuisFichier(fichierGrille, torique);

    // Lance la boucle d'affichage et d'interaction SFML
    VueSFML vue(jeu);
    vue.executer();
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        // Cas 1 : aucun argument -> lance la GUI sur data/glider.txt
        if (argc == 1) {
            return executerModeGUI("data/glider.txt", false);
        }

        std::string premierArg = argv[1];

        // Affiche l'aide et quitte proprement
        if (premierArg == "--help" || premierArg == "-h") {
            afficherAide(argv[0]);
            return 0;
        }

        // Exécute les tests unitaires -> convertit le booléen en code de retour shell (0 = succès, 1 = échec)
        if (premierArg == "--test") {
            return TestsUnitaires::executerTousLesTests() ? 0 : 1;
        }

        // Rejette toute option inconnue passée en premier argument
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
                // Sélectionne le mode d'exécution
                mode = arg;
            } else if (arg == "--torique") {
                // Active les bords toriques (grille refermée sur elle-même)
                torique = true;
            } else if (!arg.empty() && arg[0] == '-') {
                // Option non reconnue
                std::cerr << "Argument inconnu : " << arg << "\n";
                afficherAide(argv[0]);
                return 1;
            } else {
                // Tente de convertir l'argument en entier positif ou nul pour max_iter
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

        // Lance le mode choisi par l'utilisateur
        if (mode == "--console") {
            return executerModeConsole(fichierGrille, maxIter, torique);
        }
        return executerModeGUI(fichierGrille, torique);

    } catch (const std::exception& e) {
        // Intercepte toute erreur (fichier introuvable, dimensions invalides, etc.) et affiche un message clair
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
}
