#include "case.hpp"

Case::Case(Typecase type) : type_(type), decouverte_(false){}

Typecase Case::getType() const {
    return type_;
}

void Case::setType(Typecase type){
    type_ = type;
}

bool Case::isObstacle() const {
    return type_==Typecase::Obstacle;
}

bool Case::isDecouverte() const {
    return decouverte_;
}

void Case::Decouverte(){
    decouverte_ = true;
}

void Case::resetDecouverte(){
    decouverte_ = false;
}
