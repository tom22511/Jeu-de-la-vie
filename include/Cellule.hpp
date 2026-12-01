#pragma once // Évite d'inclure ce fichier plusieurs fois lors de la compilation
#include "EtatCellule.hpp"
#include <memory>
 
class Cellule {
private:
    // Chaque cellule possède son état (mort, vivant, obstacle, etc.) via un pointeur unique.
    // std::unique_ptr gère la mémoire automatiquement : pas de delete à faire à la main.
    std::unique_ptr<EtatCellule> etat;
 
public:
    // Constructeur : par défaut, une cellule démarre à l'état "mort".
    // "explicit" évite des conversions implicites involontaires.
    // std::move transfère la propriété du pointeur unique vers la cellule.
    explicit Cellule(std::unique_ptr<EtatCellule> etatInitial = std::make_unique<EtatMort>())
        : etat(std::move(etatInitial)) {}
 
    // Constructeur par copie : un unique_ptr ne peut pas être copié directement,
    // on utilise donc cloner() pour créer un nouvel état indépendant pour la copie.
    Cellule(const Cellule& autre) : etat(autre.etat ? autre.etat->cloner() : std::make_unique<EtatMort>()) {}
    
    // Opérateur d'affectation par copie (ex. : c1 = c2) :
    // on vérifie qu'on ne se copie pas soi-même (this != &autre), puis on clone l'état.
    Cellule& operator=(const Cellule& autre) {
        if (this != &autre && autre.etat) {
            etat = autre.etat->cloner();
        }
        return *this;
    }
 
    // Constructeurs et opérateurs de déplacement par défaut :
    // déplacer un unique_ptr est rapide et sûr (noexcept).
    Cellule(Cellule&&) noexcept = default;
    Cellule& operator=(Cellule&&) noexcept = default;
 
    // Méthodes d'accès : délèguent directement à l'objet "etat" courant.
    // "const" signifie que ces méthodes ne modifient pas la cellule.
    bool estVivante() const { return etat->estVivant(); }
    bool estModifiable() const { return etat->estModifiable(); }
    int toInt() const { return etat->toInt(); }
    
    // Remplace l'état courant de la cellule par un nouvel état
    void setEtat(std::unique_ptr<EtatCellule> nouvelEtat) { etat = std::move(nouvelEtat); }
    
    // Retourne une copie de l'état courant (utile si une autre classe veut inspecter ou copier l'état).
    std::unique_ptr<EtatCellule> clonerEtat() const { return etat->cloner(); }
};