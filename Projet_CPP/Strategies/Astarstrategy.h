#pragma once
#include "strategy.h"
#include <vector>
#include "../classes_generales/position.hpp"

class AstarStrategy : public Strategy{
public:
    std::string name() const override {return "A*";}
    void step(Grille& g, Agent& a) override;

private:
    std::vector<Position> path_;
    std::size_t nextIndex_ = 0;

    void calculChemin(Grille& g, const Position& depart, const Position& arrivee);
    int heuristique(const Position& a, const Position& b) const;
};
