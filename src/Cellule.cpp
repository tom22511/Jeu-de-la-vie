#include "Cellule.hpp" // Inclut Cellule, EtatCellule et std::unique_ptr

// Fichier source associé à Cellule.hpp :
// Permet d'intégrer la brique Cellule dans la compilation séparée du projet.
// Les constructeurs, l'opérateur d'affectation et les accesseurs de Cellule sont déjà
// définis dans Cellule.hpp ; les garder ici en double provoquerait une erreur de lien.

namespace {
// Aide interne : vérifie si une cellule est à la fois vivante et modifiable par les règles
bool estCelluleVivanteModifiable(const Cellule& c) {
    return c.estVivante() && c.estModifiable();
}
} // namespace