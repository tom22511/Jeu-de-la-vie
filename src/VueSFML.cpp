#include "VueSFML.hpp" // Inclut la déclaration de VueSFML et SFML/Graphics.hpp

#include <algorithm> // Pour std::max, std::min et std::clamp
#include <cmath>     // Pour std::fabs et std::lround
#include <optional>  // Pour std::optional retourné par pollEvent() en SFML 3
#include <string>    // Pour composer les lectures de génération et d'intervalle

namespace {

// Paliers d'intervalle (secondes), du plus rapide au plus lent.
// Le bandeau affiche le palier courant sous forme de barres et en millisecondes.
constexpr float paliersVitesse[] = {0.02f, 0.05f, 0.10f, 0.15f, 0.20f, 0.35f, 0.50f, 0.80f, 1.20f};
constexpr int nbPaliers = static_cast<int>(sizeof(paliersVitesse) / sizeof(paliersVitesse[0]));

// Police bitmap 5x7 : chaque ligne fait 5 caractères, '#' allume un pixel.
// Dessinée avec sf::RectangleShape, elle ne charge aucun fichier .ttf.
struct Glyphe {
    char code;
    const char* lignes[7];
};

const Glyphe glyphes[] = {
    {'0', {".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###."}},
    {'1', {"..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###."}},
    {'2', {".###.", "#...#", "....#", "..##.", ".#...", "#....", "#####"}},
    {'3', {".###.", "#...#", "....#", "..##.", "....#", "#...#", ".###."}},
    {'4', {"...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#."}},
    {'5', {"#####", "#....", "####.", "....#", "....#", "#...#", ".###."}},
    {'6', {".###.", "#....", "#....", "####.", "#...#", "#...#", ".###."}},
    {'7', {"#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..."}},
    {'8', {".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###."}},
    {'9', {".###.", "#...#", "#...#", ".####", "....#", "....#", ".###."}},
    {'A', {".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"}},
    {'B', {"####.", "#...#", "#...#", "####.", "#...#", "#...#", "####."}},
    {'C', {".###.", "#...#", "#....", "#....", "#....", "#...#", ".###."}},
    {'E', {"#####", "#....", "#....", "####.", "#....", "#....", "#####"}},
    {'G', {".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".###."}},
    {'H', {"#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"}},
    {'I', {".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###."}},
    {'L', {"#....", "#....", "#....", "#....", "#....", "#....", "#####"}},
    {'M', {"#...#", "##.##", "#.#.#", "#...#", "#...#", "#...#", "#...#"}},
    {'N', {"#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#", "#...#"}},
    {'P', {"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."}},
    {'Q', {".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#"}},
    {'R', {"####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#"}},
    {'S', {".####", "#....", "#....", ".###.", "....#", "....#", "####."}},
    {'T', {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."}},
    {'U', {"#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."}},
    {'V', {"#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.."}},
};

// Retourne les 7 lignes du glyphe, ou nullptr si le caractère n'est pas dessiné
const char* const* lignesGlyphe(char caractere) {
    if (caractere >= 'a' && caractere <= 'z') {
        caractere = static_cast<char>(caractere - 'a' + 'A');
    }
    for (const Glyphe& glyphe : glyphes) {
        if (glyphe.code == caractere) {
            return glyphe.lignes;
        }
    }
    return nullptr;
}

// Largeur d'un texte : 5 pixels + 1 d'espacement par lettre, 3 pixels pour une espace
float largeurTexte(const std::string& texte, float echelle) {
    float largeur = 0.f;
    for (char caractere : texte) {
        largeur += (caractere == ' ') ? 3.f * echelle : 6.f * echelle;
    }
    return largeur;
}

// Dessine un texte pixel par pixel et renvoie l'abscisse suivant le dernier glyphe
float avancerTexte(sf::RenderWindow& fenetre, sf::RectangleShape& pixel, const std::string& texte,
                   float x, float y, float echelle, sf::Color couleur) {
    pixel.setFillColor(couleur);
    pixel.setSize({echelle, echelle});

    for (char caractere : texte) {
        if (caractere == ' ') {
            x += 3.f * echelle;
            continue;
        }

        if (const char* const* lignes = lignesGlyphe(caractere)) {
            for (int ligne = 0; ligne < 7; ++ligne) {
                const char* motif = lignes[ligne];
                for (int colonne = 0; colonne < 5; ++colonne) {
                    if (motif[colonne] == '#') {
                        pixel.setPosition({x + static_cast<float>(colonne) * echelle,
                                           y + static_cast<float>(ligne) * echelle});
                        fenetre.draw(pixel);
                    }
                }
            }
        }
        x += 6.f * echelle;
    }
    return x;
}

// Triangle tourné vers la droite, assemblé en tranches horizontales (lecture)
void dessinerLecture(sf::RenderWindow& fenetre, sf::RectangleShape& forme, float x, float y,
                     float taille, sf::Color couleur) {
    constexpr int tranches = 9;
    const float margeY = taille * 0.22f;
    const float margeX = taille * 0.30f;
    const float hauteur = taille - 2.f * margeY;
    const float epaisseur = hauteur / static_cast<float>(tranches);
    const float largeurMax = taille * 0.44f;
    const float centre = (tranches - 1) * 0.5f;

    forme.setFillColor(couleur);
    for (int i = 0; i < tranches; ++i) {
        const float rapprochement = 1.f - std::fabs(static_cast<float>(i) - centre) / centre;
        const float largeur = std::max(epaisseur, largeurMax * rapprochement);
        forme.setSize({largeur, epaisseur + 0.5f});
        forme.setPosition({x + margeX, y + margeY + static_cast<float>(i) * epaisseur});
        fenetre.draw(forme);
    }
}

// Deux barres verticales (pause)
void dessinerPause(sf::RenderWindow& fenetre, sf::RectangleShape& forme, float x, float y,
                   float taille, sf::Color couleur) {
    const float barreLargeur = taille * 0.16f;
    const float barreHauteur = taille * 0.52f;
    const float ecart = taille * 0.14f;
    const float total = barreLargeur * 2.f + ecart;
    const float origineX = x + (taille - total) * 0.5f;
    const float origineY = y + (taille - barreHauteur) * 0.5f;

    forme.setFillColor(couleur);
    forme.setSize({barreLargeur, barreHauteur});
    forme.setPosition({origineX, origineY});
    fenetre.draw(forme);
    forme.setPosition({origineX + barreLargeur + ecart, origineY});
    fenetre.draw(forme);
}

struct SegmentAide {
    const char* texte;
    bool touche; // true : pastille de touche, false : libellé discret
};

// Place la ligne d'aide. Si dessiner est faux, se contente de mesurer sa largeur.
float poserAide(sf::RenderWindow& fenetre, sf::RectangleShape& forme, bool enPause, float x, float y,
                float echelle, bool dessiner) {
    const char* action = enPause ? " LECTURE  " : " PAUSE  ";
    const SegmentAide segments[] = {
        {"ESPACE", true},  {action, false}, {"N", true},      {" PAS  ", false},
        {"HAUT", true},    {"BAS", true},   {" VITESSE  ", false}, {"R", true},
        {" RESET  ", false}, {"ECHAP", true}, {" QUITTER  ", false}, {"CLIC", true},
        {" CELLULE", false},
    };

    const sf::Color couleurTouche(248, 250, 252);
    const sf::Color couleurLibelle(176, 184, 200);

    for (const SegmentAide& segment : segments) {
        if (segment.touche) {
            const float marge = 10.f;
            const float largeurTouche = largeurTexte(segment.texte, echelle) + marge;
            if (dessiner) {
                forme.setSize({largeurTouche, 7.f * echelle + 8.f});
                forme.setPosition({x, y - 4.f});
                forme.setFillColor(sf::Color(54, 62, 82));
                fenetre.draw(forme);
                avancerTexte(fenetre, forme, segment.texte, x + marge * 0.5f, y, echelle, couleurTouche);
            }
            x += largeurTouche + 6.f;
        } else if (dessiner) {
            x = avancerTexte(fenetre, forme, segment.texte, x, y, echelle, couleurLibelle);
        } else {
            x += largeurTexte(segment.texte, echelle);
        }
    }
    return x;
}

// Indice du palier le plus proche de l'intervalle demandé au constructeur
int palierLePlusProche(float intervalle) {
    int meilleur = 0;
    float ecartMin = std::fabs(paliersVitesse[0] - intervalle);
    for (int i = 1; i < nbPaliers; ++i) {
        const float ecart = std::fabs(paliersVitesse[i] - intervalle);
        if (ecart < ecartMin) {
            ecartMin = ecart;
            meilleur = i;
        }
    }
    return meilleur;
}

} // namespace

VueSFML::VueSFML(Jeu& jeuRef, float tailleCell, float intervalle)
    : jeu(jeuRef),
      tailleCellule(std::max(8.f, tailleCell)),
      intervalleMiseAJour(std::max(0.02f, intervalle)),
      indiceVitesse(0) {
    // Cale l'intervalle sur un palier affichable par le barregraphe de vitesse
    indiceVitesse = palierLePlusProche(intervalleMiseAJour);
    intervalleMiseAJour = paliersVitesse[indiceVitesse];

    const int lignes = std::max(1, jeu.getGrille().getLignes());
    const int colonnes = std::max(1, jeu.getGrille().getColonnes());
    const float lignesF = static_cast<float>(lignes);
    const float colonnesF = static_cast<float>(colonnes);

    // Vise une fenêtre nettement plus grande que la grille brute (souvent ~300x200 à 20 px),
    // tout en restant à l'intérieur de l'écran.
    float cibleLargeur = 1280.f;
    float cibleHauteurGrille = 760.f;
    const sf::VideoMode bureau = sf::VideoMode::getDesktopMode();
    if (bureau.size.x >= 800 && bureau.size.y >= 600) {
        cibleLargeur = static_cast<float>(bureau.size.x) * 0.75f;
        cibleHauteurGrille = static_cast<float>(bureau.size.y) * 0.78f - hauteurBandeau;
    }
    cibleLargeur = std::clamp(cibleLargeur, 960.f, 1800.f);
    cibleHauteurGrille = std::clamp(cibleHauteurGrille, 600.f, 1100.f);
    if (bureau.size.x >= 640) {
        cibleLargeur = std::min(cibleLargeur, static_cast<float>(bureau.size.x) * 0.92f);
    }
    if (bureau.size.y >= 480) {
        const float hauteurMax = static_cast<float>(bureau.size.y) * 0.88f - hauteurBandeau;
        if (hauteurMax > 160.f) {
            cibleHauteurGrille = std::min(cibleHauteurGrille, hauteurMax);
        }
    }

    // Agrandit les cellules si la grille demandée tiendrait dans une fenêtre trop petite,
    // puis les réduit si le résultat dépasse la cible.
    const float facteurHausse = std::max(cibleLargeur / (colonnesF * tailleCellule),
                                          cibleHauteurGrille / (lignesF * tailleCellule));
    if (facteurHausse > 1.f) {
        tailleCellule *= facteurHausse;
    }
    const float facteurBaisse = std::min(cibleLargeur / (colonnesF * tailleCellule),
                                          cibleHauteurGrille / (lignesF * tailleCellule));
    if (facteurBaisse < 1.f) {
        tailleCellule *= facteurBaisse;
    }
    tailleCellule = std::max(3.f, tailleCellule);

    const unsigned int largeur = std::max(1u, static_cast<unsigned int>(std::lround(colonnesF * tailleCellule)));
    tailleCellule = static_cast<float>(largeur) / colonnesF;
    const unsigned int hauteurGrille =
        std::max(1u, static_cast<unsigned int>(std::lround(lignesF * tailleCellule)));
    const unsigned int hauteur = hauteurGrille + static_cast<unsigned int>(hauteurBandeau);

    // SFML 3 : sf::VideoMode attend un sf::Vector2u ({largeur, hauteur})
    fenetre.create(sf::VideoMode({largeur, hauteur}), "Jeu de la vie - C++17 / SFML");
    fenetre.setFramerateLimit(60);
}

void VueSFML::changerVitesse(int delta) {
    int indice = indiceVitesse + delta;
    if (indice < 0) {
        indice = 0;
    }
    if (indice >= nbPaliers) {
        indice = nbPaliers - 1;
    }
    indiceVitesse = indice;
    intervalleMiseAJour = paliersVitesse[indiceVitesse];
}

void VueSFML::basculerCelluleAuClic(int pixelX, int pixelY) {
    // Le bandeau occupe les ordonnées [0, hauteurBandeau). En dessous, la grille
    // reprend à l'origine : on retire ce décalage avant de calculer la ligne.
    const float x = static_cast<float>(pixelX);
    const float y = static_cast<float>(pixelY) - hauteurBandeau;
    if (y < 0.f) {
        return;
    }

    int col = static_cast<int>(x / tailleCellule);
    int ligne = static_cast<int>(y / tailleCellule);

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
            } else if (keyPressed->code == sf::Keyboard::Key::Up) {
                // Flèche haut : raccourcit l'intervalle (simulation plus rapide)
                changerVitesse(-1);
            } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                // Flèche bas : allonge l'intervalle (simulation plus lente)
                changerVitesse(1);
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

void VueSFML::afficherInterface() {
    const float largeurFenetre = static_cast<float>(fenetre.getSize().x);
    const bool enPause = jeu.estEnPause();
    const sf::Color accent = enPause ? sf::Color(240, 176, 64) : sf::Color(88, 214, 140);

    // Bande d'état (icône, génération, vitesse) puis bande d'aide, puis liseré coloré
    const float yStatut = 18.f;
    const float hStatut = 40.f;
    const float centreStatut = yStatut + hStatut * 0.5f;
    const float yBandeauAide = 66.f;
    const float basBandeauAide = hauteurBandeau - 3.f;

    sf::RectangleShape forme;

    forme.setSize({largeurFenetre, hauteurBandeau});
    forme.setPosition({0.f, 0.f});
    forme.setFillColor(sf::Color(14, 16, 22));
    fenetre.draw(forme);

    forme.setSize({largeurFenetre, basBandeauAide - yBandeauAide});
    forme.setPosition({0.f, yBandeauAide});
    forme.setFillColor(sf::Color(24, 28, 38));
    fenetre.draw(forme);

    forme.setSize({largeurFenetre, 3.f});
    forme.setPosition({0.f, basBandeauAide});
    forme.setFillColor(accent);
    fenetre.draw(forme);

    // Pastille pause / lecture : cadre coloré, fond sombre, icône géométrique
    forme.setSize({42.f, 42.f});
    forme.setPosition({16.f, centreStatut - 21.f});
    forme.setFillColor(accent);
    fenetre.draw(forme);

    forme.setSize({36.f, 36.f});
    forme.setPosition({19.f, centreStatut - 18.f});
    forme.setFillColor(sf::Color(18, 20, 28));
    fenetre.draw(forme);

    if (enPause) {
        dessinerPause(fenetre, forme, 19.f, centreStatut - 18.f, 36.f, accent);
    } else {
        dessinerLecture(fenetre, forme, 19.f, centreStatut - 18.f, 36.f, accent);
    }

    const float yTexteGrand = centreStatut - 10.5f;
    const float yTextePetit = centreStatut - 7.f;
    const sf::Color texteClair(236, 240, 246);
    const sf::Color texteDiscret(154, 162, 178);

    avancerTexte(fenetre, forme, enPause ? "PAUSE" : "LECTURE", 70.f, yTexteGrand, 3.f, accent);

    // Séparateur puis compteur de génération (plaque sombre + chiffres)
    forme.setSize({2.f, hStatut - 4.f});
    forme.setPosition({212.f, yStatut + 2.f});
    forme.setFillColor(sf::Color(52, 58, 74));
    fenetre.draw(forme);

    std::string texteGen = std::to_string(jeu.getGeneration());
    while (texteGen.size() < 4) {
        texteGen.insert(texteGen.begin(), '0');
    }

    const int millisecondes = static_cast<int>(intervalleMiseAJour * 1000.f + 0.5f);
    const std::string texteMs = std::to_string(millisecondes) + " MS";

    constexpr float pasBarre = 12.f;
    constexpr float largeurBarre = 7.f;
    const float largeurBarres = static_cast<float>(nbPaliers) * pasBarre;
    const float largeurBlocVitesse = largeurTexte("VIT", 2.f) + 12.f + largeurBarres + 12.f + largeurTexte(texteMs, 2.f);
    const float xVitesse = largeurFenetre - 18.f - largeurBlocVitesse;

    float echelleGen = 3.f;
    if (276.f + largeurTexte(texteGen, echelleGen) + 16.f > xVitesse) {
        echelleGen = 2.f;
    }
    const float yChiffres = centreStatut - (7.f * echelleGen) * 0.5f;
    const float largeurChiffres = largeurTexte(texteGen, echelleGen);

    avancerTexte(fenetre, forme, "GEN", 228.f, yTextePetit, 2.f, texteDiscret);

    forme.setSize({largeurChiffres + 14.f, hStatut});
    forme.setPosition({269.f, yStatut});
    forme.setFillColor(sf::Color(8, 10, 14));
    fenetre.draw(forme);
    avancerTexte(fenetre, forme, texteGen, 276.f, yChiffres, echelleGen, texteClair);

    // Vitesse : libellé, barres (plus il y en a, plus l'intervalle est court) et millisecondes
    const float xBarres = xVitesse + largeurTexte("VIT", 2.f) + 12.f;
    const float xMs = xBarres + largeurBarres + 12.f;
    const int barresActives = nbPaliers - indiceVitesse;

    avancerTexte(fenetre, forme, "VIT", xVitesse, yTextePetit, 2.f, texteDiscret);

    for (int i = 0; i < nbPaliers; ++i) {
        const float hauteurBarre = 8.f + static_cast<float>(i) * 3.4f;
        const bool active = i < barresActives;
        forme.setSize({largeurBarre, hauteurBarre});
        forme.setPosition({xBarres + static_cast<float>(i) * pasBarre, yStatut + hStatut - hauteurBarre});
        forme.setFillColor(active ? sf::Color(90, 196, 255) : sf::Color(40, 46, 58));
        fenetre.draw(forme);
    }

    forme.setSize({largeurTexte(texteMs, 2.f) + 12.f, hStatut});
    forme.setPosition({xMs - 6.f, yStatut});
    forme.setFillColor(sf::Color(8, 10, 14));
    fenetre.draw(forme);
    avancerTexte(fenetre, forme, texteMs, xMs, yTextePetit, 2.f, texteClair);

    // Aide des touches. L'échelle baisse si la ligne ne tient pas dans la fenêtre.
    float echelleAide = 2.f;
    const float largeurAide = poserAide(fenetre, forme, enPause, 0.f, 0.f, echelleAide, false);
    if (16.f + largeurAide > largeurFenetre - 12.f) {
        echelleAide = 1.f;
    }
    const float centreAide = (yBandeauAide + basBandeauAide) * 0.5f;
    const float yAide = centreAide - (7.f * echelleAide) * 0.5f;
    poserAide(fenetre, forme, enPause, 16.f, yAide, echelleAide, true);
}

void VueSFML::afficher() {
    fenetre.clear(sf::Color(25, 25, 30)); // Fond sombre neutre

    const Grille& grille = jeu.getGrille();
    const float gouttiere = tailleCellule >= 18.f ? 2.f : (tailleCellule >= 8.f ? 1.f : 0.f);
    const float cote = std::max(1.f, tailleCellule - gouttiere);
    sf::RectangleShape rectangle({cote, cote});

    for (int i = 0; i < grille.getLignes(); ++i) {
        for (int j = 0; j < grille.getColonnes(); ++j) {
            int code = grille.getCellule(i, j).toInt();

            // Choisit la couleur selon l'état de la cellule :
            // 1 = vivant, 2 = obstacle mort, 3 = obstacle vivant, 0 = mort
            if (code == 1) {
                rectangle.setFillColor(sf::Color(80, 220, 120));  // Vert : cellule vivante
            } else if (code == 3) {
                rectangle.setFillColor(sf::Color(220, 90, 70));   // Rouge-orangé : obstacle vivant
            } else if (code == 2) {
                rectangle.setFillColor(sf::Color(110, 115, 130)); // Gris : obstacle mort
            } else {
                rectangle.setFillColor(sf::Color(40, 42, 48));    // Gris foncé : cellule morte
            }

            // SFML 3 : setPosition attend un sf::Vector2f ({x, y}).
            // L'ordonnée est décalée de la hauteur du bandeau.
            rectangle.setPosition({static_cast<float>(j) * tailleCellule,
                                   hauteurBandeau + static_cast<float>(i) * tailleCellule});
            fenetre.draw(rectangle);
        }
    }

    afficherInterface();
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
