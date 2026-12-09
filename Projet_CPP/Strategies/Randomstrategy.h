#pragma once
#include "strategy.h"
#include <random>

class RandomStrategy : public Strategy {
public :
    explicit RandomStrategy(unsigned seed = std::random_device{}())
        : rng_(seed) {}

    std::string name() const override {return "Random";}
    void step(Grille& g, Agent& a) override;

private:
    std::mt19937 rng_;
};
