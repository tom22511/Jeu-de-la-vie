#pragma once
#include <memory>

class EtatCellule {
    public:
        // Destructeur virtuel par défaut : indispensable quand on détruit un objet dérivé via un pointeur de base
        virtual ~EtatCellule() = default;
        // Méthode virtuelle pure (= 0) : chaque état concret doit obligatoirement dire s'il est vivant ou non
        virtual bool estVivant() const = 0; 
        // Par défaut une cellule peut changer d'état (sauf obstacle)
        virtual bool estModifiable() const { return true; }
        // Convertit l'état en entier (0, 1, 2 ou 3)
        virtual int toInt() const = 0;
        // Retourne une nouvelle copie allouée de l'état courant
        virtual std::unique_ptr<EtatCellule> cloner() const = 0;
};

// État concret représentant une cellule vivante classique
class EtatVivant : public EtatCellule {
    public:
        // "override" vérifie à la compilation que la signature correspond bien à la méthode virtuelle de EtatCellule
        bool estVivant() const override { return true; }
        // Code entier 1 pour une cellule vivante
        int toInt() const override { return 1; }
        // Crée et renvoie un nouvel EtatVivant géré par un unique_ptr
        std::unique_ptr<EtatCellule> cloner() const override { return std::make_unique<EtatVivant>(); }
};

// État concret représentant une cellule morte classique
class EtatMort : public EtatCellule {
    public:
        // Une cellule morte ne peut pas avoir l'état de vivante
        bool estVivant() const override { return false; }
        // Code entier 0 pour une cellule morte
        int toInt() const override { return 0; }
        // Crée et renvoie un nouvel EtatMort
        std::unique_ptr<EtatCellule> cloner() const override { return std::make_unique<EtatMort>(); }

};

// État concret représentant une cellule obstacle (figée : ne change jamais au fil des générations)
class EtatObstacle : public EtatCellule {
    private:
        // Mémorise si l'obstacle est considéré comme vivant (3) ou mort (2) pour le voisinage
        bool vivant;
    
    public:
        // "explicit" interdit les conversions implicites accidentelles (ex: passer un booléen là où un EtatObstacle est attendu)
        // ": vivant(estVivant)" initialise l'attribut membre directement dans la liste d'initialisation
        explicit EtatObstacle(bool estVivant) : vivant(estVivant) {}
        // Renvoie l'état vivant/mort défini à la création de l'obstacle
        bool estVivant() const override { return vivant; }
        // Un obstacle est fixe : il ne peut pas être modifié par les règles d'évolution
        bool estModifiable() const override { return false; }
        // Renvoie 3 si l'obstacle est vivant, 2 s'il est mort
        int toInt() const override { return vivant ? 3 : 2; }
        
        // Clone l'obstacle en conservant sa valeur "vivant"
        std::unique_ptr<EtatCellule> cloner() const override { return std::make_unique<EtatObstacle>(vivant); }
};
