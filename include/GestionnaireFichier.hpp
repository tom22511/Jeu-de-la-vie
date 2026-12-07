#pragma once // Évite d'inclure ce fichier plusieurs fois lors de la compilation
#include "Grille.hpp" // Pour manipuler et retourner des objets de type Grille
#include <string> // Pour utiliser std::string (le chemin du fichier)

class GestionnaireFichier {
public:
    // Charge une grille depuis un fichier texte (ex. : la grille avec le motif de départ comme un glider).
    // "static" permet d'appeler GestionnaireFichier::charger(...) sans créer d'instance de la classe.
    // "const std::string&" évite de copier inutilement la chaîne du chemin.
    // "bool torique = false" : par défaut, la grille n'est pas torique, sauf si on précise true.
    static Grille charger(const std::string& chemin, bool torique = false);

    // Sauvegarde l'état actuel de la grille "g" dans un fichier à l'emplacement "chemin".
    // "const Grille& g" garantit que la sauvegarde ne modifie pas la grille passée en argument.
    static void sauvegarder(const std::string& chemin, const Grille& g);
};
