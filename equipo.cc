#include "equipo.hh"

equipo::equipo(){

}
//se añade delantero
void equipo::addDel(int m, tipo a, string n){
    del.push_back(jugador(m, a, n, delantero));
}

void equipo::addMid(int m, tipo a, string n){
    med.push_back(jugador(m, a, n, mediocentro));
}

void equipo::addDef(int m, tipo a, string n){
    def.push_back(jugador(m, a, n, defensa));
}

void equipo::addPor(int m, tipo a, string n){
    por=jugador(m, a, n, portero);
}
//devuelve el vector con todos los delanteros
vector<jugador> equipo::getdel(){
    return this->del;
}
//devuelve el vector con todos los medios
vector<jugador> equipo::getmid(){
    return this->med;
}
//devuelve el vector con todos los defensas
vector<jugador> equipo::getdef(){
    return this->def;
}

jugador equipo::getpor(){
    return this->por;
}
//se borra el jugador con nombre n
void equipo::borrar(string &n){
    for (int i=0; i < del.size();++i){
        if (del[i].getnombre()==n) {
            del.erase(del.begin() + i);
        }
    }
    for (int i=0; i < med.size();++i){
        if (med[i].getnombre()==n) med.erase(med.begin() + i);
    }
    for (int i=0; i < def.size();++i){
        if (def[i].getnombre()==n) def.erase(def.begin() + i);
    }
    if (por.getnombre()==n) por=jugador();
}

string equipo::getname(){
    return this->name;
}
void equipo::setname(string n){
    this->name=n;
}