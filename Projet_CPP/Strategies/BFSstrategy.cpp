#include "BFSstrategy.h"
#include "../classes_generales/grille.hpp"
#include "../classes_generales/agent.hpp"

#include <queue>

void BFSStrategy::calculChemin(Grille& g, const Position& depart, const Position& arrivee){
    path_.clear();
    nextIndex_ = 0;

    //On vérifie que le depart et l'arrivee sont valide et ne sont pas sur des obstacles
    if(!g.isValide(depart) || !g.isValide(arrivee)) return;
    if(g.isObstacle(depart) || g.isObstacle(arrivee)) return;

    //On recupere la dimension de la grille
    const int W = g.getLongueur();
    const int H = g.getLargeur();

    //Matrice de cases visitees
    std::vector<std::vector<bool>> vis(H, std::vector<bool> (W, false));
    //Pour chaque case, on memorise sont parent pour reconstruire le chemin
    std::vector<std::vector<Position>> parent(H, std::vector<Position>(W, {-1, -1}));

    //Initialisation de BFS
    std::queue<Position> q;
    q.push(depart);
    vis[depart.y][depart.x] = true;

    bool found = false;

    while(!q.empty() && !found) {
        //On prend la prochaine case a exploree
        Position cur = q.front();
        q.pop();

        //On explore tous les voisins accessibles
        for (const auto& n : g.getVoisin(cur)){
            //On marque visite et on memorise le parent
            if(!vis[n.y][n.x]){
                vis[n.y][n.x] = true;
                parent[n.y][n.x] = cur;

                //Si on atteint l'arrivee on arrete
                if (n==arrivee){
                    found = true;
                    break;
                }
                q.push(n);
            }
        }
    }

    //Si l'arrivee n'est pas atteinte pas de chemin
    if(!vis[arrivee.y][arrivee.x]){
        return;
    }

    ////reconstruction du chemin en partant de l'arrivee
    std::vector<Position> reversed;
    Position cur = arrivee;
    reversed.push_back(cur);
    //On remonte jusqu'au depart grace aux parents
    while(!(cur == depart)){
        cur = parent[cur.y][cur.x];
        reversed.push_back(cur);
    }
    //On inverse le chemin pour avoi depart->arrivee
    path_.assign(reversed.rbegin(), reversed.rend());

    if(path_.size() >=2) nextIndex_ = 1;
    else nextIndex_ = 0;
}

void BFSStrategy::step(Grille& g, Agent& a){
    //On recupere la position actuelle et l'arrivee
    Position depart = a.getPosition();
    Position arrivee = g.trouverArrivee();

    if (arrivee.x<0 || arrivee.y<0) return;

    //On recalcul le chemin si il n'existe pas, on est arrive au bout ou la position actuelle ne correspond plus au debut du chemin
    if(path_.empty() || nextIndex_ >= path_.size() || !(path_.front() == depart)){
        calculChemin(g, depart, arrivee);
    }
    if(path_.empty() || nextIndex_ >= path_.size()) return;

    //Prochaine case a atteindre
    Position next = path_[nextIndex_];

    if(!g.isValide(next) || g.isObstacle(next)){
        path_.clear();
        return;
    }
    //On deplace l'agent
    a.mouvement(next, g);
    //On passe a l'etape suivante de chemin
    nextIndex_++;
}
