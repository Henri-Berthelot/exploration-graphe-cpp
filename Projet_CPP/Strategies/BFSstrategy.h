#pragma once
#include "strategy.h"
#include "../classes_generales/position.hpp"
#include <vector>

class BFSStrategy : public Strategy {
public :
    std::string name() const override {return "BFS";}
    void step(Grille& g, Agent& a) override;

private :
    std::vector<Position> path_;
    std::size_t nextIndex_ = 0;

    void calculChemin(Grille& g, const Position& depart, const Position& arrivee);
};
