# Jeu de la vie

Compilation (console) :
    g++ -std=c++17 $(ls *.cpp | grep -v VueSFML) -o jeu

Compilation (avec SFML 2.x) :
    g++ -std=c++17 -DUSE_SFML *.cpp -o jeu -lsfml-graphics -lsfml-window -lsfml-system

Lancement :
    ./jeu planeur.txt console 10
    ./jeu planeur.txt sfml -1        (-1 = jusqu'à la fermeture de la fenêtre)

Fichier : 1re ligne "hauteur largeur", puis la grille en 0/1.
Diagrammes (PlantUML) : diagramme_*.puml -> à coller sur plantuml.com
