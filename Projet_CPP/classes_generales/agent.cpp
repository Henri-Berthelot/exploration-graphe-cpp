#include "agent.hpp"
#include "grille.hpp"

Agent::Agent(Position start) : position_(start){}

Position Agent::getPosition() const {
    return position_;
}

//Fonction de deplacement de l'agent
bool Agent::mouvement(Position nvlPos, const Grille& grille){
    //Verifie que la case que l'on souhaite atteindre est valide et n'est pas un obstacle
    if (grille.isValide(nvlPos) && !grille.isObstacle(nvlPos)){
        //Met a jour la position de l'agent
        position_=nvlPos;
        return true;
    }
    return false;
}
