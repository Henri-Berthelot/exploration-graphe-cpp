#include "Greedystrategy.h"
#include "../classes_generales/grille.hpp"
#include "../classes_generales/agent.hpp"

#include <queue>
#include <cmath>

//Voyageur de commerce

//Calcul de la distance de Manhattan entre deux position
int GreedyStrategy::distanceManhattan(const Position& a, const Position& b) const{
    return std::abs(a.x-b.x) + std::abs(a.y-b.y);
}

Position GreedyStrategy::trouverclosePiece(Grille& g, const Position& depart){
    //Recupere toutes les pieces encore presentes sur la grille
    auto pieces = g.trouverPieces();

    //Si il n'y a aucune piece on renvoie une position invalide
    if (pieces.empty()) return {-1, -1};

    //On initialise la meilleure piece avec la premiere de la liste
    Position meilleure = pieces[0];
    int meilleureDistance = distanceManhattan(depart, meilleure);

    //On parcourt toutes les pieces et on garde celle dont la distance avec le depart est la plus petite
    for(const auto& p : pieces){
        int d = distanceManhattan(depart, p);
        if(d<meilleureDistance){
            meilleureDistance = d;
            meilleure = p;
        }
    }
    return meilleure;
}

void GreedyStrategy::calculChemin(Grille& g, const Position& depart, const Position& arrivee){
    //Reinitialise le chemin memorise
    path_.clear();
    nextIndex_ = 0;

    //Verification initiale des cases depart et arrivee
    if(!g.isValide(depart) || !g.isValide(arrivee)) return;
    if(g.isObstacle(depart) || g.isObstacle(arrivee)) return;

    //Dimension de la grille
    const int W = g.getLongueur();
    const int H = g.getLargeur();

    //Matrice des cases visitees
    std::vector<std::vector<bool>> vis(H, std::vector<bool>(W, false));
    //Matrice des parents pour reconstruire le chemin final
    std::vector<std::vector<Position>> parent(H, std::vector<Position>(W, {-1,-1}));

    //Initialisation BFS
    std::queue<Position> q;
    q.push(depart);
    vis[depart.y][depart.x] = true;

    while(!q.empty()){
        Position cur = q.front();
        q.pop();

        if(cur == arrivee) break;

        //Parcours en largeur classique (BFS) on visite tous les voisins non encore vus
        for(const auto& n : g.getVoisin(cur)){
            if(!vis[n.y][n.x]){
                vis[n.y][n.x] = true;
                parent[n.y][n.x] = cur;
                q.push(n);
            }
        }
    }

    //On abandonne si la cible n'est pas atteignable
    if(!vis[arrivee.y][arrivee.x]) return;

    //Reconstruction de chemin depuis l'arrivee
    std::vector<Position> reversed;
    Position cur = arrivee;
    reversed.push_back(cur);

    //On remonte de parent en parent jusqu'au depart
    while(!(cur == depart)){
        cur = parent[cur.y][cur.x];
        reversed.push_back(cur);
    }

    //On inverse le chemin pour avoir depart->arrivee
    path_.assign(reversed.rbegin(), reversed.rend());

    if(path_.size()>=2) nextIndex_ = 1;
    else nextIndex_ = 0;
}

void GreedyStrategy::step(Grille& g, Agent& a){
    //Position actuelle de l'agent
    Position depart = a.getPosition();

    //Logique "Greedy", tant qu'il y a des pieces, on visite la plus proche
    Position nouvelleCible;
    if(g.aDesPieces()){
        nouvelleCible = trouverclosePiece(g, depart);
    }
    //Si il n'y a plus de piece on va vers l'arrivee
    else{
        nouvelleCible = g.trouverArrivee();
    }

    if(nouvelleCible.x<0 || nouvelleCible.y<0) return;

    if(cible_ != nouvelleCible || path_.empty() || nextIndex_>=path_.size() || !(path_.front() == depart)){
        cible_ = nouvelleCible;
        calculChemin(g, depart, cible_);
    }

    if(path_.empty() || nextIndex_>=path_.size()) return;

    Position next = path_[nextIndex_];

    if(!g.isValide(next) || g.isObstacle(next)){
        path_.clear();
        nextIndex_ = 0;
        return;
    }

    a.mouvement(next, g);
    nextIndex_++;
}
