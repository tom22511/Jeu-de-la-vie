#pragma once // Évite d'inclure ce fichier plusieurs fois lors de la compilation
#include "Cellule.hpp" // Pour accéder à Cellule, EtatCellule, EtatVivant, EtatMort et std::unique_ptr

// Classe de base abstraite (interface) : définit le contrat commun à toutes les règles d'évolution
class RegleEvolution {
public:
    // Destructeur virtuel par défaut : indispensable pour détruire proprement une classe dérivée via un pointeur de base
    virtual ~RegleEvolution() = default;

    // Méthode virtuelle pure ("= 0") : chaque règle concrète doit calculer le prochain état d'une cellule
    // Retourne un std::unique_ptr<EtatCellule> (propriété exclusive du nouvel état créé)
    virtual std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& c, int voisinsVivants) const = 0;
};

// Implémentation concrète de la règle classique du Jeu de la vie (règle de Conway : B3/S23)
class RegleConway : public RegleEvolution {
public:
    // "override" garantit que la signature correspond bien à la méthode virtuelle de RegleEvolution
    std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& c, int voisinsVivants) const override {
        // Si la cellule est verrouillée / non modifiable (ex. : obstacle ou cellule fixe), elle garde son état actuel
        if (!c.estModifiable()) {
            return c.clonerEtat();
        }

        // Si la cellule est actuellement vivante : elle survit avec 2 ou 3 voisins vivants, sinon elle meurt
        if (c.estVivante()) {
            if (voisinsVivants == 2 || voisinsVivants == 3) return std::make_unique<EtatVivant>();
            return std::make_unique<EtatMort>();
        } else {
            // Si la cellule est morte : elle naît uniquement s'il y a exactement 3 voisins vivants
            if (voisinsVivants == 3) return std::make_unique<EtatVivant>();
            return std::make_unique<EtatMort>();
        }
    }
};