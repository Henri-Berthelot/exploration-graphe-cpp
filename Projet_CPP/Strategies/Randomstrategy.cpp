#include "Randomstrategy.h"
#include "../classes_generales/grille.hpp"
#include "../classes_generales/agent.hpp"

void RandomStrategy::step(Grille& g, Agent& a) {
    //Recupere la position actuelle de l'agent
    Position p = a.getPosition();
    //Recupere tous les voisins accessibles depuis cette position
    auto voisins = g.getVoisin(p);

    if(voisins.empty()) return;

    //Cree une distribution uniforme pour choisir un voisin au hasard
    std::uniform_int_distribution<int> dist(0, (int)voisins.size() -1);
    //On tire un voisin au hasard
    Position next = voisins[dist(rng_)];

    //On deplace l'agent vers la nouvelle case
    if(a.mouvement(next, g)){
        //On recupere la case atteinte et on la note comme exploree
        Case& c = g.getCase(next);
        c.Decouverte();
    }
}
