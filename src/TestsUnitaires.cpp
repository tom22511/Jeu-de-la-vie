#include "TestsUnitaires.hpp"       // Inclut la déclaration de la classe TestsUnitaires
#include "Jeu.hpp"                  // Pour tester la classe Jeu et ses générations
#include "GestionnaireFichier.hpp"  // Pour tester charger() et sauvegarder()
#include <iostream>                 // Pour afficher les résultats des tests dans la console
#include <cstdio>                   // Pour supprimer le fichier temporaire de test (std::remove)
#include <vector>                   // Pour construire des motifs sous forme de matrice d'entiers

namespace {
// Petite fonction utilitaire interne : affiche un message d'échec clair avec le nom du test
bool echec(const char* nomTest, const char* raison) {
    std::cerr << "[ECHEC] " << nomTest << " : " << raison << "\n";
    return false;
}
} // namespace

bool TestsUnitaires::testComptageVoisins() {
    // Grille 3x3 non torique avec un bloc central vivant en (1, 1)
    Grille gBornee(3, 3, false);
    gBornee.getCellule(1, 1).setEtat(std::make_unique<EtatVivant>());

    // Le coin (0, 0) est adjacent à (1, 1) : il doit voir exactement 1 voisin vivant
    if (gBornee.compterVoisinsVivants(0, 0) != 1) {
        return echec("testComptageVoisins", "Voisinage borne incorrect en (0, 0)");
    }

    // Grille 3x3 torique avec une cellule vivante en (0, 0)
    Grille gTorique(3, 3, true);
    gTorique.getCellule(0, 0).setEtat(std::make_unique<EtatVivant>());

    // En mode torique, (2, 2) reboucle vers (0, 0) : il doit donc compter (0, 0) comme voisin
    if (gTorique.compterVoisinsVivants(2, 2) != 1) {
        return echec("testComptageVoisins", "Voisinage torique incorrect en (2, 2)");
    }

    return true;
}

bool TestsUnitaires::testRegleConway() {
    RegleConway regle;
    Cellule c;

    // 1. Cellule vivante avec 2 voisins -> survit
    c.setEtat(std::make_unique<EtatVivant>());
    auto prochain = regle.calculerProchainEtat(c, 2);
    if (!prochain || !prochain->estVivant()) {
        return echec("testRegleConway", "Une cellule vivante avec 2 voisins doit survivre");
    }

    // 2. Cellule vivante avec 1 voisin -> meurt (isolement)
    prochain = regle.calculerProchainEtat(c, 1);
    if (!prochain || prochain->estVivant()) {
        return echec("testRegleConway", "Une cellule vivante avec 1 voisin doit mourir");
    }

    // 3. Cellule morte avec 3 voisins -> naît
    c.setEtat(std::make_unique<EtatMort>());
    prochain = regle.calculerProchainEtat(c, 3);
    if (!prochain || !prochain->estVivant()) {
        return echec("testRegleConway", "Une cellule morte avec 3 voisins doit naitre");
    }

    return true;
}

bool TestsUnitaires::testObstacles() {
    Grille g(3, 3, false);
    // Obstacle vivant (3) entouré de 3 voisins vivants : il doit rester vivant et non modifiable
    g.getCellule(1, 1).setEtat(std::make_unique<EtatObstacle>(true));
    g.getCellule(0, 1).setEtat(std::make_unique<EtatVivant>());
    g.getCellule(1, 0).setEtat(std::make_unique<EtatVivant>());
    g.getCellule(1, 2).setEtat(std::make_unique<EtatVivant>());

    if (g.getCellule(1, 1).estModifiable()) {
        return echec("testObstacles", "Un obstacle ne doit pas etre modifiable");
    }

    RegleConway regle;
    g.appliquerRegle(regle);

    // Après évolution, (1, 1) doit toujours être un obstacle vivant (code 3)
    if (g.getCellule(1, 1).toInt() != 3) {
        return echec("testObstacles", "L'obstacle vivant doit conserver l'etat 3");
    }

    return true;
}

bool TestsUnitaires::testMotifsEtComparaison() {
    // Motif simple en croix / ligne de 3 cellules vivantes (clignotant / blinker)
    std::vector<std::vector<int>> motif = {
        {0, 1, 0},
        {0, 1, 0},
        {0, 1, 0}
    };

    Grille g1(5, 5, false);
    Grille g2(5, 5, false);
    g1.placerMotif(1, 1, motif);
    g2.placerMotif(1, 1, motif);

    if (!g1.estEgale(g2)) {
        return echec("testMotifsEtComparaison", "Deux grilles identiques devraient etre egales");
    }

    g2.getCellule(0, 0).setEtat(std::make_unique<EtatVivant>());
    if (g1.estEgale(g2)) {
        return echec("testMotifsEtComparaison", "Deux grilles differentes ne doivent pas etre egales");
    }

    return true;
}

bool TestsUnitaires::testSauvegardeEtChargement() {
    const std::string fichierTemp = "test_grille_temp.txt";

    Grille originale(4, 4, false);
    originale.getCellule(0, 1).setEtat(std::make_unique<EtatVivant>());
    originale.getCellule(2, 2).setEtat(std::make_unique<EtatObstacle>(false));
    originale.getCellule(3, 3).setEtat(std::make_unique<EtatObstacle>(true));

    try {
        GestionnaireFichier::sauvegarder(fichierTemp, originale);
        Grille rechargee = GestionnaireFichier::charger(fichierTemp, false);
        std::remove(fichierTemp.c_str()); // Nettoie le fichier temporaire après le test

        if (!originale.estEgale(rechargee)) {
            return echec("testSauvegardeEtChargement", "La grille rechargee differe de l'originale");
        }
    } catch (const std::exception& e) {
        std::remove(fichierTemp.c_str());
        return echec("testSauvegardeEtChargement", e.what());
    }

    return true;
}

bool TestsUnitaires::testJeu() {
    Jeu jeu(5, 5, false);
    if (jeu.getGeneration() != 0) {
        return echec("testJeu", "La generation initiale doit etre 0");
    }

    // Place un clignotant horizontal de 3 cellules vivantes sur la ligne 2
    jeu.getGrille().getCellule(2, 1).setEtat(std::make_unique<EtatVivant>());
    jeu.getGrille().getCellule(2, 2).setEtat(std::make_unique<EtatVivant>());
    jeu.getGrille().getCellule(2, 3).setEtat(std::make_unique<EtatVivant>());

    jeu.prochaineGeneration();
    if (jeu.getGeneration() != 1) {
        return echec("testJeu", "La generation doit passer a 1 apres prochaineGeneration()");
    }

    // Après 1 étape, le clignotant devient vertical : (1,2), (2,2) et (3,2) doivent être vivants
    const Grille& g = jeu.getGrille();
    if (!g.getCellule(1, 2).estVivant() || !g.getCellule(2, 2).estVivant() || !g.getCellule(3, 2).estVivant()) {
        return echec("testJeu", "Le clignotant aurait du pivoter verticalement");
    }

    return true;
}

bool TestsUnitaires::executerTousLesTests() {
    bool ok = true;
    ok = testComptageVoisins() && ok;
    ok = testRegleConway() && ok;
    ok = testObstacles() && ok;
    ok = testMotifsEtComparaison() && ok;
    ok = testSauvegardeEtChargement() && ok;
    ok = testJeu() && ok;

    if (ok) {
        std::cout << "[OK] Tous les tests unitaires ont reussi.\n";
    }
    return ok;
}