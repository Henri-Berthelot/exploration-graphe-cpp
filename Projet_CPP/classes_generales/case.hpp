#pragma once

#ifndef CASE_HPP
#define CASE_HPP

//Utilisation de enum class pour représenter les différents types de cases afin d'éviter les conflits de noms.
enum class Typecase {
    Vide,
    Obstacle,
    Piece,
    Depart,
    Arrivee

};

class Case
{
private:
    //Stocke le type actuel de la case
    Typecase type_;
    //Indique si la case à été explorée
    bool decouverte_;
public:
    //Constructeur qui indique que les cases créé sont des cases vides
    Case(Typecase type = Typecase::Vide);

    //Getter qui retourne le type de la case
    Typecase getType() const;
    //Setter pour modifier le type de la case
    void setType(Typecase type);
    
    bool isObstacle() const;
    bool isDecouverte() const;

    void Decouverte();

    bool isPiece() const {return type_ == Typecase::Piece;}
    bool isArrivee() const {return type_ == Typecase::Arrivee;}

    void resetDecouverte();

};





#endif
