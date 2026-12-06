#pragma once
#include <iostream>
#include "equipo.hh"
#include <time.h>
#include <stdlib.h>
#include <cmath>
#include <utility>
#include <chrono>
#include <thread>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>
#include <map>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QGraphicsItemAnimation>
#include <QTimeLine>
#include <QTimer>
#include <functional>
#include <QMessageBox>
#include <QCoreApplication>
#include <vector>
#include <algorithm>

typedef enum{
    local,
    visitante,
}Tequipo;

typedef enum{
    alto,
    medio,
    bajo
}altura;

struct posesion{
    jugador j;
    Tequipo e;
    altura posicion;
    int count;
};

class MyForm;

class partido{
    posesion balon;
    int gv=0, gl=0;
    
    public:
    equipo l;
    equipo v;
    template <typename T>
    bool contiene(const std::vector<T>& v, const T& valor) {
        return std::find(v.begin(), v.end(), valor) != v.end();
    }
        partido();

        ~partido();

        static void wait(int i);

        void start(QWidget *widget, int t);

        bool comprobar();

        void disputa(jugador atacante, jugador defensa);

        void falta(jugador atacante, jugador defensor);

        void penalti();

        void expulsion(QString j, bool roja);

        void decision(pos p);

        bool extremos(int n, vector<jugador> &l, vector<jugador> &v);

        void pasemed(Tequipo e);

        void pasedel(Tequipo e);

        void pasedef(Tequipo e);

        void cortapase(jugador &r);

        void chut(jugador &j, jugador &p, Tequipo e);

        void chancebloqueo(int &chance, jugador &j, jugador &d, int evento);

        void saquelocal();

        void saquevisitante();

        void cambioaltura();

        int chancechut(int diff);

        int chancereduction(int a, int d);
    
        int chancedisputa(int diff);

        int getchancetirar();

        int getchanceCortarPase();

        int getchanceEventoMedio();

        int getchanceTiroMediocentro();

        int getchanceSuperEventoMedio();

        int getchanceEventoDelantero();

        int getchanceSuperEventoDelantero();

        int getchanceSaltarDefender();

        int getchanceEventoDefensa();

        int getchanceSuperEventoDefensa();

        int afinidad(jugador &j, jugador &p);

        void addLocal(string n, int m, string a, string p);

        void addVisitante(string n, int m, string a, string p);

        void borrarLocal(string &n);

        void borrarVisitante(string &n);

        void cleanL();

        void cleanV();

        void habilitarsiguiente();

        void moverItem(QGraphicsItem* item, QPointF destino, int duracion);

        void pasarPelota(const QString& a);

        void setpelota(QGraphicsEllipseItem* pel);

        void setMyForm(MyForm* m);

        void setseed(QString& s);

        void setscene(QGraphicsScene* escena);

        void delLocal(QString pos, QString n);

        void delVisitante(QString pos, QString n);

        void corner(Tequipo e);

        void pintaVisitante(QString pos, QString n);

        void pintaLocal(QString pos, QString n);

        void agregarJugador(const QString &nombre, int x, int y, QColor color);
        
        void moverVarios(QList<QGraphicsItem *> &items, QList<QPointF> &destinos, int duracionMs);

        void pararAnimacion();

        void altoLocal();

        void medioLocal();

        void bajoLocal();

        void altoVisitante();

        void medioVisitante();

        void bajoVisitante();

        void initialpos();

        void pintaregate(jugador &a, jugador &d, bool win);

        void setanimaciones(bool a);

    private:
    int prevpasemedio=0;
    MyForm* myForm =nullptr;
    bool saque;
    QWidget* widget;
    bool cambio=true;
    int jugada=0;
    int evento;
    bool mediaparte=false;
    bool final=false;
    bool prevpase=false;
    jugador ultimo;
    QList<QGraphicsItem*> movs;
    QList<QPointF> destinos;
    QGraphicsScene *scene;
    map<QString,QGraphicsItemGroup*> posicion;
    map<QString,int> amarillas;
    int anchoCampo = 400;  // horizontal
    int altoCampo = 700;   // vertical
    QGraphicsEllipseItem *pelota;
    vector<QString> ldef;
    vector<QString> lmed;
    vector<QString> ldel;
    vector<QString> vdef;
    vector<QString> vmed;
    vector<QString> vdel;
    QVariantAnimation *anim = nullptr;
    QEventLoop *loop = nullptr;
    bool animCancelada = false;
    bool regate=false;
    QPointF prevposAt;
    bool hayPrevPos=false;
    int seed;
    bool animaciones=true;
    int eventodel=0;
    int eventomed=0;
    int eventodef=0;
    bool boolfalta=false;
};