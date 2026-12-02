#include "EtatCellule.hpp" // Inclut les définitions d'EtatCellule, EtatVivant, EtatMort et EtatObstacle

// Fichier source associé à EtatCellule.hpp :
// Les méthodes d'EtatCellule, EtatVivant, EtatMort et EtatObstacle sont actuellement définies
// directement dans l'en-tête. Ce fichier garantit qu'une unité de traduction dédiée existe
// pour ce module et peut accueillir des fonctions auxiliaires liées aux états si nécessaire.

namespace {
// Fonction anonyme (interne à ce fichier .cpp) : convertit un entier (0..3) en libellé lisible
// Utile pour le débogage ou l'affichage console sans exposer de symbole global.
const char* nomEtatDepuisCode(int code) {
    switch (code) {
        case 1: return "Vivant";
        case 2: return "Obstacle (mort)";
        case 3: return "Obstacle (vivant)";
        default: return "Mort";
    }
}
} // namespace