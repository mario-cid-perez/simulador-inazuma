#include <iostream>
#include <string>
using namespace std;
typedef enum {
    aire,
    montaña,
    fuego,
    bosque
} tipo;

typedef enum {
    delantero,
    mediocentro,
    defensa,
    portero
} pos;

class jugador{
    int media;
    tipo afinidad;
    string nombre;
    pos p;

    public:
        jugador();

        jugador(int m, tipo a, string nombre, pos p);

        int getmedia();
        
        tipo gettipo();

        string getnombre();

        pos getpos();

        void setmedia(int x);
};