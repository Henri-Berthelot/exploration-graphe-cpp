#pragma once

#ifndef GRILLE_HPP
#define GRILLE_HPP

#include <vector>
#include <random>
#include "position.hpp"
#include "case.hpp"

class Grille {
    private:
        int Longueur_; //Nombre de colonnes dans la grille
        int Largeur_; //Nombre de lignes dans la grille
        Position arrivee_{-1, -1}; //Initialisation de la case d'arrivee
        std::vector<std::vector<Case>> cases_;
        //Représentation 2D de la grille : premier vector = lignes(y) et second vector = colonnes(x)
        //On accède donc aux cases avec cases_[y][x]
    public:
        Grille(int Longueur, int Largeur); //Constructeur: créé une grille de dim LongueurxLargeur

        //Getters en lecture seule:
        int getLongueur() const;
        int getLargeur() const;

        bool isValide(Position p) const; //Verifie si une position p est bien dans les bornes de la grille
        bool isObstacle(Position p) const;//Verifie si la case à la position p est un obstacle
        
        Case& getCase(Position p);
        const Case& getCase(Position p) const;
        //Deux versions de getCase: version non const : permet de modifier la case
        //Version const: permet seulement de la lire
        
        std::vector<Position> getVoisin(Position p) const;
        //Retourne les voisins accessibles de p

        //Retourne une matrice booleens indiquant les cases atteignables depuis la case depart
        std::vector<std::vector<bool>> atteignable(Position depart) const;

        //Verifie si la grille est valide : arrivee existe, elle est atteignable et toutes les pieces sont atteignables
        bool isGrillevalid(Position depart) const;

        //Reinitialise toutes les cases avec le type fill
        void reset(Typecase fill = Typecase::Vide);
        void generateRandom(
            Position depart,
            int nbObstacles,
            int nbPieces,
            unsigned seed = std::random_device{}()
        );
        //Getter de la position de la case d'arrivee memorisee
        Position getArrivee() const {return arrivee_;}

        //Verifie si la position p correspond a l'arrivee
        bool isArrivee(Position p) const;

        //Parcourt toute la grille pour retrouver l'arrivee
        Position trouverArrivee() const;

        //Retourne la liste de toutes les positions contenant une piece
        std::vector<Position> trouverPieces() const;

        //Retourne true si il reste au moins une piece dans la grille
        bool aDesPieces() const;

};
#endif
