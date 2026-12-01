#pragma once
#include "Cellule.hpp"

class RegleEvolution {
public:
    virtual ~RegleEvolution() = default;
    virtual std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& c, int voisinsVivants) const = 0;
};

class RegleConway : public RegleEvolution {
public:
    std::unique_ptr<EtatCellule> calculerProchainEtat(const Cellule& c, int voisinsVivants) const override {
        if (!c.estModifiable()) {
            return c.clonerEtat();
        }
        if (c.estVivante()) {
            if (voisinsVivants == 2 || voisinsVivants == 3) return std::make_unique<EtatVivant>();
            return std::make_unique<EtatMort>();
        } else {
            if (voisinsVivants == 3) return std::make_unique<EtatVivant>();
            return std::make_unique<EtatMort>();
        }
    }
};