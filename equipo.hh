#include <iostream>
#include <vector>
#include <QString>
using namespace std;
#include "jugador.hh"



class equipo{
    vector<jugador> del;
    vector<jugador> med;
    vector<jugador> def;
    jugador por;
    string name="default";
    public:
        equipo();
        int rojas=0;
        vector<jugador> getdel();
        vector<jugador> getmid();
        vector<jugador> getdef();
        jugador getpor();
        void addDel(int media, tipo a, string n);
        void addMid(int media, tipo a, string n);
        void addDef(int media, tipo a, string n);
        void addPor(int media, tipo a, string n);
        void borrar(string &n);
        string getname();
        void setname(string n);
};