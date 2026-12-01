#pragma once // Évite d'inclure ce fichier plusieurs fois lors d'une même compilation
#include "Cellule.hpp" // Pour accéder à Cellule, EtatCellule, EtatVivant, EtatMort et std::unique_ptr

// Classe de base abstraite (interface) : définit le comportement attendu de toute règle d'évolution
class RegleEvolution {
public:
    // Destructeur virtuel par défaut : garantit la destruction complète d'une sous-classe via un pointeur/référence de base
    virtual ~RegleEvolution() = default;

    // Méthode virtuelle pure ("= 0") : chaque règle concrète calcule le prochain état d'une cellule "c"
    // selon son nombre de voisins vivants, et retourne un nouvel état géré par std::unique_ptr
    virtual std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& c, int voisinsVivants) const = 0;
};

// Règle concrète du Jeu de la vie classique (règle de Conway : survie avec 2 ou 3 voisins, naissance avec 3)
class RegleConway : public RegleEvolution {
public:
    // "override" vérifie à la compilation que la signature correspond bien à la méthode virtuelle de RegleEvolution
    std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& c, int voisinsVivants) const override {
        // Si la cellule est verrouillée / non modifiable (ex. : obstacle fixe), elle conserve son état actuel cloné
        if (!c.estModifiable()) {
            return c.clonerEtat();
        }

        // Si la cellule est actuellement vivante : survie avec 2 ou 3 voisins vivants, sinon elle meurt
        if (c.estVivante()) {
            if (voisinsVivants == 2 || voisinsVivants == 3) return std::make_unique<EtatVivant>();
            return std::make_unique<EtatMort>();
        } else {
            // Si la cellule est morte : elle devient vivante uniquement si elle a exactement 3 voisins vivants
            if (voisinsVivants == 3) return std::make_unique<EtatVivant>();
            return std::make_unique<EtatMort>();
        }
    }
};
