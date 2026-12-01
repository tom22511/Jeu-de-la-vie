Implémentation orientée objet du Jeu de la vie de John Conway en C++17, réalisée dans le cadre du projet de Programmation Orientée Objet.

Le programme permet de simuler l'évolution d'une grille cellulaire à partir d'un fichier d'entrée selon deux modes :

* Mode console : sauvegarde de chaque génération dans un dossier dédié (`<nom_fichier>_out/`).
* Mode graphique : affichage temps réel via SFML 3 avec contrôle de la vitesse de simulation.

Principe et particularités du Jeu de la vie
Conçu par le mathématicien John Horton Conway en 1970, le Jeu de la vie est un automate cellulaire : un jeu « sans joueur » où l'évolution du système est entièrement déterminée par son état initial, sans intervention extérieure au cours de la simulation.

Règles d'évolution
