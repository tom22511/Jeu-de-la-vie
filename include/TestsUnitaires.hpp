#pragma once // Évite les inclusions multiples de ce fichier d'en-tête

class TestsUnitaires {
public:
    // Exécute l'ensemble des tests unitaires du projet
    // Retourne true si tous les tests passent, false sinon
    static bool executerTousLesTests();

private:
    // Vérifie le calcul des voisins vivants en mode borné et en mode torique
    static bool testComptageVoisins();

    // Vérifie les règles de survie, mort et naissance de RegleConway (B3/S23)
    static bool testRegleConway();

    // Vérifie qu'un obstacle (vivant ou mort) reste figé malgré les évolutions ou motifs
    static bool testObstacles();

    // Vérifie placerMotif et estEgale sur deux grilles
    static bool testMotifsEtComparaison();

    // Vérifie la sauvegarde puis le rechargement d'une grille via GestionnaireFichier
    static bool testSauvegardeEtChargement();

    // Vérifie la boucle d'évolution et le compteur de génération dans Jeu
    static bool testJeu();
};