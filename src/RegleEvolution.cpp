#include "RegleEvolution.hpp" // Inclut RegleEvolution et RegleConway (ainsi que Cellule.hpp)

// Fichier source associé à RegleEvolution.hpp :
// RegleEvolution (interface abstraite) et RegleConway (règle B3/S23) sont déjà définies
// dans l'en-tête. Ce .cpp permet d'inclure ce module dans les cibles de compilation
// et d'héberger des fonctions internes à l'unité de traduction si besoin.

namespace {
// Fonction utilitaire locale : vérifie si un nombre de voisins correspond à la naissance (3)
bool conditionsNaissanceConway(int voisinsVivants) {
    return voisinsVivants == 3;
}

// Fonction utilitaire locale : vérifie si un nombre de voisins correspond à la survie (2 ou 3)
bool conditionsSurvieConway(int voisinsVivants) {
    return voisinsVivants == 2 || voisinsVivants == 3;
}
} // namespace