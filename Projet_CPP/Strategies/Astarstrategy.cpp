#include "Astarstrategy.h"
#include "../classes_generales/grille.hpp"
#include "../classes_generales/agent.hpp"

#include <queue>
#include <limits>
#include <cmath>

//Fonction heuristique de A* estime la distance restante jusqu'a l'arrivee
int AstarStrategy::heuristique(const Position& a, const Position& b) const {
    //Calcul de la distance de Manhattan
    return std::abs(a.x-b.x) + std::abs(a.y-b.y);
}

void AstarStrategy::calculChemin(Grille& g, const Position& depart, const Position& arrivee) {
    //On reinitialise le chemin memorise
    path_.clear();
    nextIndex_ = 0;

    //Verification initial des cases depart et arrivee
    if(!g.isValide(depart) || !g.isValide(arrivee)) return;
    if(g.isObstacle(depart) || g.isObstacle(arrivee)) return;

    //Dimensions de la grille
    const int W = g.getLongueur();
    const int H = g.getLargeur();

    //On initialise les couts avec valeur infini
    const int INF = std::numeric_limits<int>::max();

    //gScore[y][x] = cout reel depuis le depart jusqu'a cette case
    std::vector<std::vector<int>> gScore(H, std::vector<int>(W, INF));

    //fScore[y][x] = cout estime total = gScore + heuristique jusqu'a l'arrivee
    std::vector<std::vector<int>> fScore(H, std::vector<int>(W, INF));

    //closed[y][x] indique si la case a deja ete traitee definitivement
    std::vector<std::vector<bool>> closed(H, std::vector<bool>(W, false));

    //Pour reconstruire le chemin final, pour chaque case on memorise la case precedente
    std::vector<std::vector<Position>> parent(H, std::vector<Position>(W, {-1,-1}));

    //Structure qui represente un noeud dans la file de priorite
    struct Node {
        //On stocke f le cout estime total et pos la position correspondante
        int f;
        Position pos;

        //operator ">" sert à ordonner les elements dans la priority queue
        bool operator>(const Node& other) const {
            return f > other.f;
        }
    };

    //File de priorite : l'element avec le plus petit f est traite en premier
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openSet;

    //Cout reel du depart vers lui meme = 0
    gScore[depart.y][depart.x] = 0;
    //Score total estime depuis le depart
    fScore[depart.y][depart.x] = heuristique(depart, arrivee);
    //On ajoute le depart dans l'ensemble ouvert
    openSet.push({fScore[depart.y][depart.x], depart});

    while(!openSet.empty()){
        //On recupere la case la plus prometteuse (plus petit f)
        Position current = openSet.top().pos;
        openSet.pop();

        ////si la case a deja ete traitee definitivement, on l'ignore (une meme case peut etre ajoutee plusieurs fois
        if(closed[current.y][current.x]) continue;
        closed[current.y][current.x] = true;

        //On arrete quand on atteint l'arrivee
        if (current == arrivee){
            break;
        }

        //On examine tout les voisins accessibles
        for (const auto& voisin : g.getVoisin(current)){
            //Si deja traite on saute
            if(closed[voisin.y][voisin.x]) continue;
            //Nouveau cout reel si on passe par current (+1 car il y a eu deplacement)
            int tentativeG = gScore[current.y][current.x] +1;

            //On a trouve un meilleur chemin vers ce voisin
            if (tentativeG < gScore[voisin.y][voisin.x]){
                //On memorise que le parent optimal est current
                parent[voisin.y][voisin.x] = current;
                //Mise a jour du cout reel
                gScore[voisin.y][voisin.x] = tentativeG;
                //Mise a jour du cout total estime : cout deja parcouru + estimation restante
                fScore[voisin.y][voisin.x] = tentativeG + heuristique(voisin, arrivee);

                //On ajoute ce voisin dans la file de priorite
                openSet.push({fScore[voisin.y][voisin.x], voisin});
            }
        }
    }

    if(parent[arrivee.y][arrivee.x].x ==-1 && !(depart == arrivee)){
        return;
    }

    //On commence la reconstruction depuis l'arrivee
    std::vector<Position> reversed;
    Position cur = arrivee;
    reversed.push_back(cur);

    //On remonte de parent en parent jusqu'au depart
    while(!(cur == depart)){
        cur = parent[cur.y][cur.x];
        if(cur.x == -1 && cur.y == -1){
            path_.clear();
            nextIndex_ = 0;
            return;
        }
        reversed.push_back(cur);
    }
    path_.assign(reversed.rbegin(), reversed.rend());

    if (path_.size()>= 2) nextIndex_ = 1;
    else nextIndex_ = 0;
}

void AstarStrategy::step(Grille& g, Agent& a){
    //On recupere la position actuelle de l'agent et de l'arrivee
    Position depart =  a.getPosition();
    Position arrivee = g.trouverArrivee();

    if(arrivee.x < 0 || arrivee.y < 0) return;
    //On recalcul le chemin si il est vide, on est au bout ou la position actuelle ne correspond plus au debut du chemin
    if(path_.empty() || nextIndex_ >= path_.size() || !(path_.front() == depart)){
        calculChemin(g, depart, arrivee);
    }

    if(path_.empty() || nextIndex_ >=path_.size()) return;

    //Prochaine case prevue
    Position next = path_[nextIndex_];

    if(!g.isValide(next) || g.isObstacle(next)){
        path_.clear();
        nextIndex_ = 0;
        return;
    }

    //Deplacement de l'agent
    a.mouvement(next, g);
    //On avance dans le chemin memorise
    nextIndex_++;
}
