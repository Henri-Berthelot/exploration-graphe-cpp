#pragma once
#include "strategy.h"
#include "../classes_generales/position.hpp"
#include <vector>

class GreedyStrategy : public Strategy{
public:
    std::string name() const override {return "Greedy";}
    void step(Grille& g, Agent& a) override;

private:
    std::vector<Position> path_;
    std::size_t nextIndex_ = 0;
    Position cible_{-1,-1};

    void calculChemin(Grille& g, const Position& depart, const Position& arrivee);
    Position trouverclosePiece(Grille& g, const Position& depart);
    int distanceManhattan(const Position& a, const Position& b) const;
};
