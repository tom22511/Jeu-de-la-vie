# Compilateur C++ utilisé (GNU g++)
CXX = g++

# Options de compilation :
# -std=c++17 : active le standard C++17
# -Wall -Wextra : active les avertissements courants et supplémentaires pour repérer les bugs potentiels
# -Iinclude : indique à g++ de chercher les fichiers d'en-tête (.h / .hpp) dans le dossier include/
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# Options d'édition de liens (linking) : lie les bibliothèques graphiques SFML nécessaires
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

# Récupère automatiquement tous les fichiers sources .cpp dans src/
SRC = $(wildcard src/*.cpp)

# Déduit la liste des fichiers objets (.o) correspondants à partir de SRC
OBJ = $(SRC:.cpp=.o)

# Nom de l'exécutable final généré à la racine du projet
EXEC = jeu_de_la_vie

# Cible par défaut (exécutée quand tu tapes simplement `make`) : demande de construire $(EXEC)
all: $(EXEC)

# Règle d'édition de liens : assemble tous les fichiers .o en l'exécutable $(EXEC)
$(EXEC): $(OBJ)
	$(CXX) $(OBJ) -o $(EXEC) $(LDFLAGS)

# Règle générique de compilation : transforme chaque src/foo.cpp en src/foo.o
# $< représente le premier prérequis (le .cpp), $@ représente la cible (le .o)
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Cible de nettoyage (`make clean`) : supprime les fichiers objets et l'exécutable
clean:
	rm -f src/*.o $(EXEC)
