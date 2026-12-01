#pragma once
#include "Grille.hpp"
#include <string>

class GestionnaireFichier {
public:
    static Grille charger(const std::string& chemin, bool torique = false);
    static void sauvegarder(const std::string& chemin, const Grille& g);
};