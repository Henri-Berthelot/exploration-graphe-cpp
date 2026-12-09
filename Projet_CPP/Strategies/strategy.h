#pragma once
#include<string>

class Grille;
class Agent;

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::string name() const = 0;
    virtual void step(Grille& g, Agent& a) = 0;
};
