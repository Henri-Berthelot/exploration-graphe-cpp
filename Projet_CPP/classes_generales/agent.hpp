#pragma once

#ifndef AGENT_HPP
#define AGENT_HPP
#include "position.hpp"

class Grille;

class Agent {
    private:
        //Position actuelle de l'agent dans la grille
        Position position_;

    public:
        //Constructeur qui initialise l'agent a la position donnee
        Agent(Position start);

        //Retourne la position actuelle de l'agent
        Position getPosition() const;

        bool mouvement(Position nvlPos, const Grille& grille);
};


#endif
