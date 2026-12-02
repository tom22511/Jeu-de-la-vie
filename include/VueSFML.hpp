#pragma once // Évite les inclusions multiples de ce fichier d'en-tête

#include "Jeu.hpp"           // Pour piloter et lire la simulation (Grille, génération, pause)
#include <SFML/Graphics.hpp> // Pour la fenêtre, les formes géométriques et la boucle d'événements

class VueSFML {
private:
    Jeu& jeu;                  // Référence vers l'instance de Jeu affichée et pilotée
    sf::RenderWindow fenetre;  // Fenêtre graphique SFML
    float tailleCellule;       // Taille (en pixels) d'une cellule à l'écran
    float intervalleMiseAJour; // Temps (en secondes) entre deux générations automatiques
    int indiceVitesse;         // Palier courant (0 = intervalle le plus court)
    sf::Clock horloge;         // Chronomètre pour cadencer l'évolution automatique

    // Hauteur du bandeau supérieur. La grille est dessinée en dessous,
    // et les clics souris sont convertis en retranchant ce décalage.
    static constexpr float hauteurBandeau = 112.f;

    // Traite les événements clavier et souris (fermeture, pause, pas à pas, vitesse, clic)
    void traiterEvenements();

    // Met à jour la simulation si le jeu n'est pas en pause et que l'intervalle est écoulé
    void mettreAJourSimulation();

    // Dessine la grille et l'état courant des cellules dans la fenêtre
    void afficher();

    // Dessine le bandeau (pause, génération, vitesse, aide) sans police externe
    void afficherInterface();

    // Modifie manuellement une cellule ciblée par un clic souris (respecte estModifiable())
    void basculerCelluleAuClic(int pixelX, int pixelY);

    // Décale le palier de vitesse : delta négatif accélère, delta positif ralentit
    void changerVitesse(int delta);

public:
    // Constructeur : ouvre une fenêtre lisible à partir des dimensions de la grille.
    // tailleCellule est une taille de départ : elle est agrandie si la grille tient
    // dans une fenêtre trop petite, ou réduite si elle dépasserait l'écran.
    VueSFML(Jeu& jeu, float tailleCellule = 20.f, float intervalleMiseAJour = 0.2f);

    // Lance la boucle principale d'affichage et d'interaction jusqu'à fermeture de la fenêtre
    void executer();
};
