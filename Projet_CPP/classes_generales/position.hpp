#pragma once

//Coordonnees de la position dans la grille
struct Position{
    int x;
    int y;

    //Surcharge de l'operateur "==" afin de comparer des positions
    bool operator==(const Position& other) const{
        return x == other.x && y == other.y;
    }
    //Surcharge de l'operateur "!="
    bool operator!=(const Position& other) const{
        return !(*this == other);
    }
};
