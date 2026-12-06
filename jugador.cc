#include "jugador.hh"

jugador::jugador(){
    this->afinidad=aire;
    this->media=60;
    this->nombre="s";
    this->p=defensa;
}

jugador::jugador(int m, tipo a, string nombre, pos p){
    this->afinidad=a;
    this->media=m;
    this->nombre=nombre;
    this->p=p;
}

int jugador::getmedia(){
    return this->media;
}

tipo jugador::gettipo(){
    return this->afinidad;
}

string jugador::getnombre(){
    return this->nombre;
}

pos jugador::getpos(){
    return this->p;
}

void jugador::setmedia(int x){
    this->media=x;
}