# Exploration de graphe & comparaison d'algorithmes (C++ / Qt)

Projet de C++ réalisé à **CPE Lyon** (4e année, filière IMI, 2025–2026).

Un agent explorateur se déplace dans une grille 2D vue comme un graphe : chaque case est un nœud, chaque déplacement (haut, bas, gauche, droite) une arête. La grille contient des obstacles, des pièces à ramasser et une case d'arrivée. Une interface Qt permet de visualiser l'agent et de comparer plusieurs stratégies d'exploration.

## Fonctionnalités

- Génération aléatoire de grilles (obstacles, pièces), avec vérification que l'arrivée et toutes les pièces sont atteignables
- Quatre stratégies interchangeables :
  - **Aléatoire** : déplacement vers un voisin au hasard
  - **BFS** : parcours en largeur, plus court chemin en graphe non pondéré
  - **A\*** : f(n) = g(n) + h(n), avec une `std::priority_queue`
  - **Glouton** : va vers la pièce la plus proche, puis vers l'arrivée
- Visualisation des déplacements dans une interface graphique Qt

## Architecture

Le projet suit le modèle **MVC** et le patron de conception **Stratégie** :

```
Projet_CPP/
├── main.cpp
├── classes_generales/   # Modèle : Grille, Case, Agent, Position
├── Strategies/          # Classe abstraite Strategy + Random, BFS, A*, Greedy
└── Interface/           # Vue / contrôleur Qt : MainWindow, GrilleWidget
```

Notions de C++ mises en œuvre : POO, polymorphisme (`virtual`), références, conteneurs STL (`std::vector`, `std::queue`, `std::priority_queue`), C++17.

## Comparaison des stratégies

| Stratégie | Points forts | Points faibles |
|---|---|---|
| Aléatoire | Simple, aucune connaissance requise | Très inefficace, imprévisible |
| BFS | Garantit le plus court chemin | Consommation mémoire élevée |
| A* | Optimal et rapide avec une bonne heuristique | Dépend de la qualité de l'heuristique |
| Glouton | Très rapide, peu de calculs | Peut rester bloqué dans des impasses |

La présentation complète du projet se trouve dans `Projet Exploration Graphe.pptx`.

## Compiler et lancer

Prérequis : **Qt 6** (ou Qt 5) avec le module Widgets, **CMake ≥ 3.16**, un compilateur C++17.

```bash
cd Projet_CPP
cmake -B build -DCMAKE_PREFIX_PATH=/chemin/vers/Qt/6.x/gcc_64
cmake --build build
./build/Projet_CPP
```

Le projet peut aussi être ouvert directement dans **Qt Creator** via `CMakeLists.txt`.

## Pistes d'amélioration

- Afficher le chemin calculé et les cases explorées
- Ajouter des métriques (nœuds explorés, mémoire, temps)
- Nouveaux algorithmes : Dijkstra, DFS, algorithmes génétiques
