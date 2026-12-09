#include "grille.hpp"
#include <queue>

Grille::Grille(int Longueur, int Largeur) : Longueur_(Longueur), Largeur_(Largeur), cases_(Largeur, std::vector<Case>(Longueur)){}

int Grille::getLongueur() const {
    return Longueur_;
}

int Grille::getLargeur() const {
    return Largeur_;
}

bool Grille::isValide(Position p) const {
    return p.x >=0 && p.x < Longueur_ && p.y >=0 && p.y < Largeur_;
}

bool Grille::isObstacle(Position p) const {
    if (!isValide(p)) return true;
    return cases_[p.y][p.x].isObstacle();
}

Case& Grille::getCase(Position p) {
    return cases_[p.y][p.x];
}

const Case& Grille::getCase(Position p) const {
    return cases_[p.y][p.x];
}

std::vector<Position> Grille::getVoisin(Position p) const{
    //Liste des voisins accessibles
    std::vector<Position> voisins;

    //Les deplacements possibles : haut, bas, gauche, droite
    std::vector<Position> directions = {
        {0, -1}, {0,1}, {-1, 0}, {1,0}
    };

    for (const auto& d: directions) {
        Position nvlPos{p.x +d.x, p.y +d.y};
        if (isValide(nvlPos) && !isObstacle(nvlPos)){
            voisins.push_back(nvlPos);
        }   
    }
    return voisins;
}

void Grille::reset(Typecase fill) {
    for(int y=0; y<Largeur_;++y){
        for(int x=0; x<Longueur_;++x){
            cases_[y][x].setType(fill);
            cases_[y][x].resetDecouverte();
        }
    }
}

void Grille::generateRandom(Position depart, int nbObstacles, int nbPieces, unsigned seed){
    const int essaiMax = 500;
    unsigned currentSeed = seed;
    //On a jusqu'a 500 essaus pour generer une grille valide

    for(int attempt = 0; attempt<essaiMax; attempt++){
        std::mt19937 rng(currentSeed++);
        //Generateur pseudo-aleatoire Mersenne Twister, on change de seed a chaque essai

        //On vide la grille avant de la regenerer
        reset(Typecase::Vide);

        //On place la case depart et on la marque comme decouverte si sa position est valide
        if(isValide(depart)){
            getCase(depart).setType(Typecase::Depart);
            getCase(depart).Decouverte();
        }

        std::uniform_int_distribution<int> dx(0, Longueur_ -1);
        std::uniform_int_distribution<int> dy(0, Largeur_ -1);

        auto randomEmptyCell = [&]()-> Position{
            while (true) {
                Position p{dx(rng), dy(rng)};
                if(!isValide(p)) continue;
                if(p==depart) continue;

                if(getCase(p).getType()==Typecase::Vide)
                    return p;

            }
        };

        int Obstacleplace = 0;
        //Place les obstacles sur les cases vides
        while (Obstacleplace< nbObstacles) {
            Position p =randomEmptyCell();
            getCase(p).setType(Typecase::Obstacle);
            Obstacleplace++;
        }

        //Place l'arrivee sur une case vide
        Position arrivee = randomEmptyCell();
        getCase(arrivee).setType(Typecase::Arrivee);

        int Pieceplace=0;
        //Place les pieces sur les cases vides
        while(Pieceplace<nbPieces){
            Position p =randomEmptyCell();
            getCase(p).setType(Typecase::Piece);
            Pieceplace++;
        }

        //On verifie la validite de la grille
        if(isGrillevalid(depart)){
            return;
        }
    }
}

//fonction qui retourne la matrice des cases atteignables depuis le depart
std::vector<std::vector<bool>> Grille::atteignable(Position depart) const {
    std::vector<std::vector<bool>> vis(Largeur_, std::vector<bool>(Longueur_, false));

    if(!isValide(depart) || isObstacle(depart)) return vis;

    std::queue<Position> q;
    q.push(depart);
    vis[depart.y][depart.x] = true;

    while(!q.empty()){
        Position cur = q.front();
        q.pop();

        for(const auto& n : getVoisin(cur)) {
            if(!vis[n.y][n.x]){
                vis[n.y][n.x] = true;
                q.push(n);
            }
        }
    }
    return vis;
}

//Fonction qui retourne true
bool Grille::isGrillevalid(Position depart) const {
    //Calcul des cases atteignables depuis le depart
    auto vis = atteignable(depart);

    bool foundArrivee = false;
    bool arriveeAtteignable = false;

    for(int y = 0; y<Largeur_;y++){
        for(int x = 0;x<Longueur_;x++){
            Position p{x,y};
            const Case& c = getCase(p);

            //Si on trouve l'arrivee, on verifie qu'elle est atteignable
            if(c.getType()==Typecase::Arrivee) {
                foundArrivee = true;
                if(vis[y][x]) arriveeAtteignable = true;
            }
            //si une piece n'est pas atteignable on rejette la grille
            if(c.getType() == Typecase::Piece) {
                if(!vis[y][x]) return false;

                auto voisins = getVoisin(p);
                if(voisins.empty()) return false;
            }
        }
    }
    if(!foundArrivee) return false;
    if(!arriveeAtteignable) return false;

    return true;
}
//Parcourt la grille à la recherche de la case de type: Arrivee
Position Grille::trouverArrivee() const {
    for(int y =0; y<Largeur_;y++) {
        for(int x=0; x<Longueur_;x++) {
            Position p{x,y};
            if(getCase(p).getType() ==Typecase::Arrivee) {
                return p;
            }
        }
    }
    return {-1,-1};
}
bool Grille::isArrivee(Position p) const{
    if(!isValide(p)) return false;
    return getCase(p).getType() ==Typecase::Arrivee;
}

std::vector<Position> Grille::trouverPieces() const {
    std::vector<Position> pieces;

    for(int y = 0; y<Largeur_;++y){
        for(int x=0;x<Longueur_;++x){
            Position p{x,y};
            if(getCase(p).getType() == Typecase::Piece){
                pieces.push_back(p);
            }
        }
    }
    return pieces;
}

bool Grille::aDesPieces() const {
    for(int y = 0; y<Largeur_;++y){
        for(int x = 0; x<Longueur_;++x){
            if(getCase({x,y}).getType() == Typecase::Piece){
                return true;
            }
        }
    }
    return false;
}
