#include "VueSFML.hpp" // Inclut la déclaration de VueSFML et SFML/Graphics.hpp
#include <algorithm>   // Pour std::max
#include <optional>    // Pour std::optional retourné par pollEvent() en SFML 3

VueSFML::VueSFML(Jeu& jeuRef, float tailleCell, float intervalle)
    : jeu(jeuRef),
      tailleCellule(std::max(4.f, tailleCell)),         // Évite des cellules invisibles ou négatives
      intervalleMiseAJour(std::max(0.01f, intervalle)) // Évite un intervalle nul ou négatif
{
    // Calcule la largeur et la hauteur de la fenêtre selon la grille et la taille d'une case
    unsigned int largeur = static_cast<unsigned int>(jeu.getGrille().getColonnes()) *
                           static_cast<unsigned int>(tailleCellule);
    unsigned int hauteur = static_cast<unsigned int>(jeu.getGrille().getLignes()) *
                           static_cast<unsigned int>(tailleCellule);

    // SFML 3 : sf::VideoMode attend un sf::Vector2u ({largeur, hauteur})
    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie - C++17 / SFML");
    fenetre.setFramerateLimit(60);
}

void VueSFML::basculerCelluleAuClic(int pixelX, int pixelY) {
    // Convertit les coordonnées écran (pixels) en indices de grille (ligne, colonne)
    int col = static_cast<int>(static_cast<float>(pixelX) / tailleCellule);
    int ligne = static_cast<int>(static_cast<float>(pixelY) / tailleCellule);

    Grille& grille = jeu.getGrille();

    // Vérifie que le clic est bien à l'intérieur des bornes de la grille
    if (ligne >= 0 && ligne < grille.getLignes() && col >= 0 && col < grille.getColonnes()) {
        Cellule& cellule = grille.getCellule(ligne, col);

        // Ne modifie pas une cellule figée (ex. : EtatObstacle)
        if (!cellule.estModifiable()) {
            return;
        }

        // Alterne simplement entre vivant (1) et mort (0)
        if (cellule.estVivante()) {
            cellule.setEtat(std::make_unique<EtatMort>());
        } else {
            cellule.setEtat(std::make_unique<EtatVivant>());
        }
    }
}

void VueSFML::traiterEvenements() {
    // SFML 3 : pollEvent() retourne un std::optional<sf::Event> et utilise des sous-types d'événements
    while (const std::optional evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const auto* keyPressed = evenement->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::Space) {
                // Touche Espace : met en pause ou relance l'évolution automatique
                jeu.basculerPause();
            } else if (keyPressed->code == sf::Keyboard::Key::Right ||
                       keyPressed->code == sf::Keyboard::Key::N) {
                // Flèche droite ou touche N : avance d'une génération manuellement
                jeu.prochaineGeneration();
            } else if (keyPressed->code == sf::Keyboard::Key::R) {
                // Touche R : réinitialise la grille courante avec les mêmes dimensions
                const Grille& g = jeu.getGrille();
                jeu.reinitialiser(g.getLignes(), g.getColonnes());
            } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                fenetre.close();
            }
        } else if (const auto* mousePressed = evenement->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePressed->button == sf::Mouse::Button::Left) {
                basculerCelluleAuClic(mousePressed->position.x, mousePressed->position.y);
            }
        }
    }
}

void VueSFML::mettreAJourSimulation() {
    // N'avance automatiquement que si le jeu n'est pas en pause
    if (!jeu.estEnPause() && horloge.getElapsedTime().asSeconds() >= intervalleMiseAJour) {
        jeu.prochaineGeneration();
        horloge.restart(); // Redémarre le chronomètre pour le prochain pas
    }
}

void VueSFML::afficher() {
    fenetre.clear(sf::Color(25, 25, 30)); // Fond sombre neutre

    const Grille& grille = jeu.getGrille();
    sf::RectangleShape rectangle({tailleCellule - 1.f, tailleCellule - 1.f});

    for (int i = 0; i < grille.getLignes(); ++i) {
        for (int j = 0; j < grille.getColonnes(); ++j) {
            int code = grille.getCellule(i, j).toInt();

            // Choisit la couleur selon l'état de la cellule :
            // 1 = vivant, 2 = obstacle mort, 3 = obstacle vivant, 0 = mort
            if (code == 1) {
                rectangle.setFillColor(sf::Color(80, 220, 120));   // Vert : cellule vivante
            } else if (code == 3) {
                rectangle.setFillColor(sf::Color(220, 90, 70));    // Rouge-orangé : obstacle vivant
            } else if (code == 2) {
                rectangle.setFillColor(sf::Color(110, 115, 130));  // Gris : obstacle mort
            } else {
                rectangle.setFillColor(sf::Color(40, 42, 48));     // Gris foncé : cellule morte
            }

            // SFML 3 : setPosition attend un sf::Vector2f ({x, y})
            rectangle.setPosition({static_cast<float>(j) * tailleCellule,
                                   static_cast<float>(i) * tailleCellule});
            fenetre.draw(rectangle);
        }
    }

    fenetre.display();
}

void VueSFML::executer() {
    horloge.restart();
    while (fenetre.isOpen()) {
        traiterEvenements();
        mettreAJourSimulation();
        afficher();
    }
}
