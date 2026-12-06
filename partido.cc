#include "partido.hh"
#include "MyForm.h"

partido::partido(){

}

partido::~partido() {
    final=true;
    pararAnimacion();
}

void partido::wait(int ms){
    QEventLoop loop;
    QTimer::singleShot(ms, &loop, &QEventLoop::quit);
    loop.exec();
}
//se genera un partido
void partido::start(QWidget *w, int t){
    widget=w;
    if (comprobar()) {
        cout << "algo ha fallado" << endl;
        return;
    }
    gv=0;
    gl=0;
    jugada=0;
    if (t!=1) ++jugada;
    mediaparte=false;
    final=false;
    prevpase=false;
    ultimo=jugador();
    animCancelada=false;
    amarillas=map<QString,int> ();
    eventodel=0;
    eventomed=0;
    eventodef=0;
    //l.crearlocal();
    //v.crearvisitante();
    saquelocal();
    int zz=time(NULL);
    if (seed!=-1) zz=seed;
    srand(zz);
    int prejugada=0;
    cout << zz << endl;
    balon.e=local;
    wait(1000);
    movs.clear();
    destinos.clear();
    prevpasemedio=0;
    while(jugada<90 and not final and not animCancelada){
            cout << jugada << ": ";
            decision(balon.j.getpos());
            if (boolfalta) boolfalta=false;
            if (saque) saque=false;
            ++jugada;
            if(cambio or not regate){
                if (balon.posicion==alto and balon.e==local) altoLocal();
                else if (balon.posicion==medio and balon.e==local) medioLocal();
                else if (balon.posicion==bajo and balon.e==local) bajoLocal();
                else if (balon.posicion==alto and balon.e==visitante) altoVisitante();
                else if (balon.posicion==medio and balon.e==visitante) medioVisitante();
                else if (balon.posicion==bajo and balon.e==visitante) bajoVisitante();
                for(auto j:posicion) j.second->setZValue(0);
                if (cambio) cambio=false;
                if (not regate) regate=true;
                
            }
            //cout << balon.posicion << "   ";
            if (jugada>30 and balon.posicion!=alto and not mediaparte) {
                mediaparte=true;
                cout << endl << "media parte" << endl << endl;
                if (rand()%100 < 6){
                    wait(1000);
                    cout << "pelea en el túnel de vestuarios!!" << endl;
                    int n=rand()%4+1;
                    for (int i=0;i<n;++i){
                        wait(1000);
                        int j=rand()%posicion.size();
                        auto it = posicion.begin();
                        advance(it, j);      
                        if (amarillas[it->first]==0) {
                            amarillas[it->first]++;
                            QString a=it->first;
                            cout << "amarilla para " << a.toStdString() << endl;
                        }
                    }
                    cout << endl;
                }
                hayPrevPos=false;
                movs.clear();
                destinos.clear();
                saquevisitante();
                prejugada=jugada;
            } if (jugada>prejugada+30 and balon.posicion!=alto) final=true;
    }
    if (not animCancelada) cout << gl << " - " << gv << endl;
    cout << "eventos de delantero " << eventodel << endl;
    cout << "eventos de medio " << eventomed << endl;
    cout << "eventos de defensa " << eventodef << endl;
}
//se comprueba que no falte nadie en ninguna posicion
bool partido::comprobar(){
    bool r=false;
    if (l.getdef().size()<2) {
        cout << "falta defensa local" << endl;
        r=true;
    }
    if (l.getmid().size()<2) {
        cout << "falta medio local" << endl;
        r=true;
    }
    if (l.getdel().size()<2) {
        cout << "falta delantero local" << endl;
        r=true;
    }
    jugador j;
    if (l.getpor().getnombre() == j.getnombre()) {
        cout << "falta portero local" << endl;
        r=true;
    }
    if (v.getdef().size()<2) {
        cout << "falta defensa visitante" << endl;
        r=true;
    }
    if (v.getmid().size()<2) {
        cout << "falta medio visitante" << endl;
        r=true;
    }
    if (v.getdel().size()<2) {
        cout << "falta delantero visitante" << endl;
        r=true;
    }
    if (v.getpor().getnombre() == j.getnombre()) {
        cout << "falta portero visitante" << endl;
        r=true;
    }
    return r;
}
//se decide de forma random segun la situacion de campo la siguente acción
void partido::decision(pos p){
    int random=rand()%100;
    evento=rand()%100;
    switch(p){
        case delantero:
            //en alto
            if (balon.posicion==alto and random < getchancetirar()*balon.count+25*prevpasemedio) { 
                jugador port= (balon.e==local)? v.getpor():l.getpor();
                chut(balon.j,port,balon.e);
            }
            else if (balon.posicion==alto and random < getchancetirar()*balon.count+20) pasedel(balon.e);
            else if (balon.posicion==alto and random < getchancetirar()*balon.count+20+10) pasemed(balon.e);
            else if (balon.posicion==alto and random >= getchancetirar()*balon.count+20+10 and not boolfalta) {
                int size=(balon.e==local)? v.getdef().size():l.getdef().size();
                int n=rand()%size;                              
                jugador j=(balon.e==local)?v.getdef()[n]:l.getdef()[n];
                vector<jugador> atacante;
                vector<jugador> defensor;
                if (balon.e==local){
                    atacante=l.getdel();
                    defensor=v.getdef();
                } else {
                    atacante=v.getdel();
                    defensor=l.getdef();
                }
                while(ultimo.getnombre()==j.getnombre() or extremos(n, atacante, defensor)){
                    n=rand()%size;                              
                    j=(balon.e==local)?v.getdef()[n]:l.getdef()[n];
                }
                ultimo=j;
                balon.count+=2;
                disputa(balon.j,j);
            }
            //en medio
            else if (balon.posicion==medio and random < getchanceTiroMediocentro()) {
                jugador port= (balon.e==local)? v.getpor():l.getpor();
                cout << "Tiro desde mediocentro" << endl;
                chut(balon.j,port,balon.e);
            }
            else if (balon.posicion==medio and random < 25+getchanceTiroMediocentro()) pasedel(balon.e);
            else if (balon.posicion==medio and random<30+25+getchanceTiroMediocentro()) pasemed(balon.e);
            else if (balon.posicion==medio and random < 50+30+25+getchanceTiroMediocentro() and not boolfalta) {
                int size=(balon.e==local)? v.getmid().size():l.getmid().size();
                int n=rand()%size;                              
                jugador j=(balon.e==local)? v.getmid()[n]:l.getmid()[n];
                vector<jugador> atacante;
                vector<jugador> defensor;
                if (balon.e==local){
                    atacante=l.getdel();
                    defensor=v.getmid();
                } else {
                    atacante=v.getdel();
                    defensor=l.getmid();
                }
                while(ultimo.getnombre()==j.getnombre() or extremos(n,atacante,defensor)){
                    n=rand()%size;                              
                    j=(balon.e==local)?v.getmid()[n]:l.getmid()[n];
                }
                ultimo=j;
                disputa(balon.j,j);
            } else pasemed(balon.e);
            prevpasemedio=0;
            break;

        case mediocentro:
            //probabilidad pase
            if (random < 20*balon.count and balon.posicion==medio) pasedel(balon.e),prevpasemedio=1; //pase en medio
            else if (random < 20*balon.count+25 and balon.posicion==medio and not prevpase) pasemed(balon.e), prevpase=true;          
            else if (random < 30 and balon.posicion==alto) pasedel(balon.e);    //pase en alto
            else if (random < 30+30 and balon.posicion==alto and not prevpase) pasemed(balon.e), prevpase=true;     
            //chuta mediocentro
            else if (random <30+30+10*balon.count and balon.posicion==alto){
                jugador port= (balon.e==local)? v.getpor():l.getpor();
                chut(balon.j,port,balon.e);
                prevpase=false;
            }
            //probabilidad disputa
            else if (balon.posicion==medio and not boolfalta){
                int size=(balon.e==local)? v.getdel().size():l.getdel().size();
                int n=rand()%size;                              
                jugador j=(balon.e==local)?v.getdel()[n]:l.getdel()[n];
                vector<jugador> atacante;
                vector<jugador> defensor;
                if (balon.e==local){
                    atacante=l.getmid();
                    defensor=v.getdel();
                } else {
                    atacante=v.getmid();
                    defensor=l.getdel();
                }
                while(ultimo.getnombre()==j.getnombre() or extremos(n,atacante,defensor)){
                    n=rand()%size;                              
                    j=(balon.e==local)?v.getdel()[n]:l.getdel()[n];
                }
                prevpase=false;
                ultimo=j;
                disputa(balon.j,j);
            } else if (balon.posicion==alto and not boolfalta){
                int size=(balon.e==local)? v.getmid().size():l.getmid().size();
                int n=rand()%size; 
                jugador j=(balon.e==local)?v.getmid()[n]:l.getmid()[n];
                vector<jugador> atacante;
                vector<jugador> defensor;
                if (balon.e==local){
                    atacante=l.getmid();
                    defensor=v.getmid();
                } else {
                    atacante=v.getmid();
                    defensor=l.getmid();
                }
                while(ultimo.getnombre()==j.getnombre() or extremos(n,atacante,defensor)){
                    n=rand()%size;                            
                    j=(balon.e==local)?v.getmid()[n]:l.getmid()[n];

                }
                prevpase=false;
                ultimo=j;
                disputa(balon.j,j);

            } else pasemed(balon.e);
        break;

        case defensa:
            if (random < 85 or boolfalta) pasemed(balon.e);
            else {
                int size=(balon.e==local)? v.getdel().size():l.getdel().size();
                int n=rand()%size;                               
                jugador j=(balon.e==local)?v.getdel()[n]:l.getdel()[n];
                vector<jugador> atacante;
                vector<jugador> defensor;
                if (balon.e==local){
                    atacante=l.getdef();
                    defensor=v.getdel();
                } else {
                    atacante=v.getdef();
                    defensor=l.getdel();
                }
                while(ultimo.getnombre()==j.getnombre() or extremos(n,atacante,defensor)){
                    n=rand()%size;                              
                    j=(balon.e==local)?v.getdel()[n]:l.getdel()[n];
                }
                ultimo=j;
                disputa(balon.j,j);
            }  

        break;

        case portero:
            pasedef(balon.e);
        break;
    }
}
//se comprueba si 2 jugadores estan en el extremo opuesto
bool partido::extremos(int n, vector<jugador> &a, vector<jugador> &d){
    if (a.size()<3 or d.size()<3) return false;
    if (n==0 and a[a.size()-1].getnombre()==balon.j.getnombre()) {
        return true;
    }
    else if (n==d.size()-1 and a[0].getnombre()==balon.j.getnombre()) {
        return true;
    }
    else return false;
}
//se pasa a un medio
void partido::pasemed(Tequipo e){
    int size=(e==local)? l.getmid().size():v.getmid().size();
    int n=rand()%size;
    jugador j;
    string nombre=balon.j.getnombre();

    if (e==local) {
        j=l.getmid()[n];
        while(j.getnombre()==balon.j.getnombre()) {
            n=rand() % size;
            j=l.getmid()[n];
        }
    }
    else  {
        j=v.getmid()[n];
        while(j.getnombre()==balon.j.getnombre()) {
            n=rand() % size;
            j=v.getmid()[n];
        }
    }
    cout << nombre << " se la pasa a " << j.getnombre() << endl;
    if (rand() % 100 < getchanceCortarPase() and not saque){
        cortapase(j);
        return;
    }

    if (balon.j.getpos()!=defensa) ++balon.count;
    else {
        balon.count=4;
    }
    balon.j=j;
    cambioaltura();
    

    QString aux=QString::fromStdString(balon.j.getnombre());
    movs.append(pelota);
    destinos.append(posicion[aux]->pos());
    regate=false;

    if(hayPrevPos){
        movs.append(posicion[QString::fromStdString(nombre)]);
        destinos.append(prevposAt);
        hayPrevPos=false;
    }                
    moverVarios(movs,destinos,1500);
}
//se pasa a un delantero, posibilidad de evento de mediocentro
void partido::pasedel(Tequipo e){
    int size=(e==local)? l.getdel().size():v.getdel().size();
    int n=rand()%size;
    jugador j;
    string nombre=balon.j.getnombre();
    //sacar delantero
    if (e==local) {
        j=l.getdel()[n];
        while(j.getnombre()==balon.j.getnombre()) {
            n=rand() % size;
            j=l.getdel()[n];
        }
    }
    else  {
        j=v.getdel()[n];
        while(j.getnombre()==balon.j.getnombre()) {
            n=rand() % size;
            j=v.getdel()[n];
        }
    }
    //evento mediocentro
    if(balon.j.getpos()==mediocentro){
            if (evento < getchanceSuperEventoMedio()) { 
            cout << "superevento pase al hueco" << endl;
            balon.count=10;
            balon.posicion=alto;
            cambio=true;
            ++eventomed;
        } else if (evento < getchanceEventoMedio() + getchanceSuperEventoMedio()){ 
            cout << "evento de mediocentro pase perfecto" << endl;
            balon.count+=3;
            balon.posicion=alto;
            cambio=true;
            ++eventomed;
        }
    }
    cout << nombre << " se la pasa a " << j.getnombre() << endl;
    if (rand()%100 < getchanceCortarPase() and not saque){  
        cortapase(j);
        return;
    }
    cambioaltura();
    balon.j=j;

    QString aux=QString::fromStdString(balon.j.getnombre());
    movs.append(pelota);
    destinos.append(posicion[aux]->pos());
    
    regate=false;
    if(hayPrevPos){
        movs.append(posicion[QString::fromStdString(nombre)]);
        destinos.append(prevposAt);
        hayPrevPos=false;
    }
    moverVarios(movs,destinos,1500);
}
//se pasa a un defensa
void partido::pasedef(Tequipo e){
    int size=(e==local)? l.getdef().size():v.getdef().size();
    int n=rand()%size;
    jugador j;
    string nombre=balon.j.getnombre();

    if (e==local) {
        j=l.getdef()[n];
        while(j.getnombre()==balon.j.getnombre()) {
            n=rand()%size;
            j=l.getdef()[n];
        }
    }
    else  {
        j=v.getdef()[n];
        while(j.getnombre()==balon.j.getnombre()) {
            n=rand()%size;
            j=v.getdef()[n];
        }
    }
    cout << nombre << " se la pasa a " << j.getnombre() << endl;
    if (rand() % 100 < getchanceCortarPase() and balon.j.getpos()!=portero and not saque){ 
        cortapase(j);
        return;
    }

    if (balon.j.getpos()==j.getpos()) ++balon.count;
    else balon.count=0;
    balon.posicion=bajo;
    balon.j=j;

    QString aux=QString::fromStdString(balon.j.getnombre());
    movs.append(pelota);
    destinos.append(posicion[aux]->pos());
    regate=false;
    if(hayPrevPos){
        movs.append(posicion[QString::fromStdString(nombre)]);
        destinos.append(prevposAt);
        hayPrevPos=false;
    }  
    moverVarios(movs,destinos,1500);
}

void partido::cortapase(jugador &r){
    int size;
    int n;
    jugador j=jugador();
    if(balon.posicion==bajo and balon.e==local){
        size=v.getdel().size();
        n=rand() % size;
        j=v.getdel()[n];
        n=rand() % size;
        auto x= l.getdef();
        auto y=v.getdel();
        while(extremos(n,x,y)) {
            n=rand() % size;
            j=v.getdel()[n];
        }
        balon.posicion=alto;
        balon.count=2;
        balon.e=visitante;
    } else if (balon.posicion==medio and balon.e==local){
        size=v.getmid().size();
        n=rand() % size;
        j=v.getmid()[n];
        n=rand() % size;
        auto x=l.getmid();
        auto y=v.getmid();
        while(extremos(n,x,y)) {
            n=rand() % size;
            j=v.getmid()[n];
        }
        balon.posicion=medio;
        balon.count=2;
        balon.e=visitante;
    } else if (balon.posicion==alto and balon.e==local){
        size=v.getdef().size();
        n=rand() % size;
        j=v.getdef()[n];
        n=rand() % size;
        auto x=l.getdel();
        auto y=v.getdef();
        while(extremos(n,x,y)) {
            n=rand() % size;
            j=v.getdef()[n];
        }
        balon.posicion=bajo;
        balon.count=2;
        balon.e=visitante;
    } else if(balon.posicion==bajo and balon.e==visitante){
        size=l.getdel().size();
        n=rand() % size;
        j=l.getdel()[n];
        n=rand() % size;
        auto x=v.getdef();
        auto y=l.getdel();
        while(extremos(n,x,y)) {
            n=rand() % size;
            j=l.getdel()[n];
        }
        balon.posicion=alto;
        balon.count=2;
        balon.e=local;
    } else if (balon.posicion==medio and balon.e==visitante){
        size=l.getmid().size();
        n=rand() % size;
        j=l.getmid()[n];
        n=rand() % size;
        auto x=v.getmid();
        auto y=l.getmid();
        while(extremos(n,x,y)) {
            n=rand() % size;
            j=l.getmid()[n];
        }
        balon.posicion=medio;
        balon.count=2;
        balon.e=local;
    } else if (balon.posicion==alto and balon.e==visitante){
        size=l.getdef().size();
        n=rand() % size;
        j=l.getdef()[n];
        n=rand() % size;
        auto x=v.getdel();
        auto y=l.getdef();
        while(extremos(n,x,y)) {
            n=rand() % size;
            j=l.getdef()[n];
        }
        balon.posicion=bajo;
        balon.count=2;
        balon.e=local;
    }

    regate=true;
    
    auto* gr1 = posicion[QString::fromStdString(r.getnombre())];
    auto* gr2 = posicion[QString::fromStdString(balon.j.getnombre())];

    QPointF centro = (gr1->pos() + gr2->pos()) / 2.0;
    balon.j=j;
    cout << balon.j.getnombre() << " lo corta" << endl;
    movs.append(pelota);
    destinos.append(centro);
    movs.append(posicion[QString::fromStdString(j.getnombre())]);
    destinos.append(centro);
    moverVarios(movs,destinos,750);
}
//se genera una disputa
void partido::disputa(jugador atacante, jugador defensor){
    if (rand()%100 < 5){ //6
        pintaregate(atacante,defensor,false);
        falta(atacante, defensor);
        return;
    }
    float chance=75+chancedisputa(atacante.getmedia()-defensor.getmedia()+afinidad(atacante, defensor)); //chance a ponderar
    int random= rand()%100;
    if (chance > random) {
        cout << atacante.getnombre() <<" se va de " << defensor.getnombre() << endl;
        pintaregate(atacante, defensor, true);
    } else {        //disputa perdida
        balon.e=(balon.e==local)? visitante:local;
        balon.j=defensor;
        balon.count=0;
        if (balon.posicion==alto) balon.posicion=bajo;
        else if (balon.posicion==medio) balon.posicion=medio;
        else if (balon.posicion==bajo) {
            balon.posicion=alto;
            balon.count=6;
        }
        cout << defensor.getnombre() << " le roba el balon a " << atacante.getnombre() << endl;
        pintaregate(atacante,defensor,false);
    } regate=true;
    balon.count++;
}

void partido::falta(jugador atacante, jugador defensor){
    QGraphicsItem* posFalta = posicion[QString::fromStdString(atacante.getnombre())];
    cout << "falta de " << defensor.getnombre() << endl;
    QPointF x=pelota->pos();
    bool expulsado=false;
    if (rand()%100 < 10){ 
        cout << "roja para " << defensor.getnombre() << endl;
        expulsion(QString::fromStdString(defensor.getnombre()), true);
        (balon.e==local)? ++v.rojas:++l.rojas;
        expulsado=true;
    }
    else if (rand()%100 < 20){
        cout << "amarilla para " << defensor.getnombre() << endl;
        if (amarillas[QString::fromStdString(defensor.getnombre())]==0) ++amarillas[QString::fromStdString(defensor.getnombre())];
        else expulsion(QString::fromStdString(defensor.getnombre()), true);
    } 
    if (rand()%100 < 10) {
        cout << "Patadon historico, se va en camilla " << atacante.getnombre() << endl;
        expulsion(QString::fromStdString(atacante.getnombre()),false);
        posFalta=(balon.e==local)? posicion[QString::fromStdString(l.getmid()[0].getnombre())]:posicion[QString::fromStdString(v.getmid()[0].getnombre())];
        balon.j=(balon.e==local)? l.getmid()[0]:v.getmid()[0];
        if (rand()%100<30 and not expulsado){
            cout << "roja para " << defensor.getnombre() << endl;
            expulsion(QString::fromStdString(defensor.getnombre()), true);
            (balon.e==local)? ++v.rojas:++l.rojas;
        } else if (not expulsado){
            cout << "amarilla para " << defensor.getnombre() << endl;
            if (amarillas[QString::fromStdString(defensor.getnombre())]==0) ++amarillas[QString::fromStdString(defensor.getnombre())];
            else expulsion(QString::fromStdString(defensor.getnombre()), true);
        }
    }
    if (balon.posicion==alto){
        if (balon.j.getpos()==delantero and rand()%100<30) {
            penalti();
            return;
        }

        if (balon.e==local) altoLocal();
        else altoVisitante();
    } else if (balon.posicion==medio){
        if (balon.e==local) medioLocal();
        else medioVisitante();
    } else if (balon.posicion==bajo){
        if (balon.e==local) bajoLocal();
        else bajoVisitante();
    }
    balon.count+=(balon.posicion==alto)? 5:3;
    boolfalta=true;
    movs.clear();
    destinos.clear();
    movs.append(posFalta);
    destinos.append(x);
    movs.append(pelota);
    destinos.append(x);
    moverVarios(movs,destinos,10);

}

void partido::expulsion(QString j, bool roja){
    string name=j.toStdString();
    if (contiene(ldef, j)){
        this->borrarLocal(name);
        this->delLocal("defensa",j);
    } else if (contiene(lmed, j)){
        this->borrarLocal(name);
        this->delLocal("mediocentro",j);
    } else if (contiene(ldel, j)){
        this->borrarLocal(name);
        this->delLocal("delantero",j);
    } else if (contiene(vdel, j)){
        this->borrarVisitante(name);
        this->delVisitante("delantero",j);
    } else if (contiene(vmed, j)){
        this->borrarVisitante(name);
        this->delVisitante("mediocentro",j);
    } else if (contiene(vdef, j)){
        this->borrarVisitante(name);
        this->delVisitante("defensa",j);
    } else QMessageBox::warning(widget, "Jugador no encontrado", "Jugador " + j + " no encontrado");

    if (roja){
        QMessageBox::warning(widget, "Expulsión", "Roja para " + j + "\nSi no hay minimo 2 jugadores por posición cambiar de posicion a 1 jugador o quitar uno y sacar un suplente");
    } else {
        QMessageBox::warning(widget, "Lesionado!", j + " lesionado, añadir suplente");
        balon.j=(balon.e==local)? l.getmid()[0]:v.getmid()[0];
    }

    if (balon.posicion==alto){
        if (balon.e==local) altoLocal();
        else altoVisitante();
    } else if (balon.posicion==medio){
        if (balon.e==local) medioLocal();
        else medioVisitante();
    } else if (balon.posicion==bajo){
        if (balon.e==local) bajoLocal();
        else bajoVisitante();
    }
    

    myForm -> togglePause();
    int a=0;
    while(a<3 and comprobar()){
        ++a;
        if (roja){
            QMessageBox::warning(widget, "Expulsión", "Roja para " + j + "\nSi no hay minimo 2 jugadores por posición cambiar de posicion a 1 jugador o quitar uno y sacar un suplente");
        } else {
            QMessageBox::warning(widget, "Lesionado!", j + " lesionado, añadir suplente");
        }
            myForm -> togglePause();
    } ultimo=jugador();
}

void partido::penalti(){
    if (balon.e==local){
        QPointF pen=QPointF(anchoCampo/2,altoCampo * 0.9 - 3);
        destinos.append(pen);
        movs.append(pelota);
        destinos.append(pen);
        movs.append(posicion[QString::fromStdString(balon.j.getnombre())]);
        int i=1;
        for(QString j : vdef){
            QPointF pos;
            if (1){
                if (i <= vdef.size()/2) pos=QPointF(i*100/(1+vdef.size()/2),625);
                else pos=QPointF(i*100/(2+vdef.size()/2)+250,625);
            }
            ++i;
            destinos.append(pos);
            movs.append(posicion[j]);
        }
    } else {
        int i=1;
        QPointF pen=QPointF(anchoCampo/2,altoCampo * 0.1 - 3);
        destinos.append(pen);
        movs.append(pelota);
        destinos.append(pen);
        movs.append(posicion[QString::fromStdString(balon.j.getnombre())]);
        for(QString j : ldef){
            QPointF pos;
            if (ldef.size()%2==0){
                if (i <= ldef.size()/2) pos=QPointF(i*100/(1+ldef.size()/2),75);
                else pos=QPointF(i*100/(2+ldef.size()/2)+250,75);
            }
            ++i;
            destinos.append(pos);
            movs.append(posicion[j]);
        }
    }
    moverVarios(movs,destinos,10);
    wait(1000);
    cout << balon.j.getnombre() <<" chuta el penalti" << endl;
    wait(1000);
    if (rand()%100 < 60){
        cout << "gooooooooool" << endl;
        if(balon.e==local) {
            ++gl;
            pasarPelota(QString::fromStdString(v.getpor().getnombre()));
            moverItem(pelota,QPointF(posicion[QString::fromStdString(v.getpor().getnombre())]->pos().x(), posicion[QString::fromStdString(v.getpor().getnombre())]->pos().y() + 15), 1500);
            saquevisitante();
            hayPrevPos=false;
        }
        else {
            ++gv;
            pasarPelota(QString::fromStdString(l.getpor().getnombre()));
            moverItem(pelota,QPointF(posicion[QString::fromStdString(l.getpor().getnombre())]->pos().x(), posicion[QString::fromStdString(l.getpor().getnombre())]->pos().y() - 15), 1500);
            saquelocal();
            hayPrevPos=false;
        }
    } else {
        balon.j=(balon.e==local)? v.getpor():l.getpor();
        balon.count=0;
        balon.posicion=bajo;
        balon.e=(balon.e==local)? visitante:local;
        cout << balon.j.getnombre() <<" la para" << endl;
        pasarPelota(QString::fromStdString(balon.j.getnombre()));
        cambio=true;
        hayPrevPos=false;
    }
    cambio=true;
    regate=false;
    movs.clear();
    destinos.clear();
}
//el jugador chuta y se calcula y comprueba si es gol o no, posibilidad de eventos de portero, delantero o defensa
void partido::chut(jugador &j, jugador &p, Tequipo e){
    cout << "chuta " << j.getnombre() << endl; 
    int random= rand()%100;
    int chance=50+chancechut(j.getmedia()-p.getmedia()+afinidad(j,p));        //probabilidad de gol inicial
    
    //evento delantero
    if (balon.j.getpos()==delantero){
        if (evento < getchanceSuperEventoDelantero()) { 
            chance=100;
            cout << "superevento SUUUPERTIROO" << endl;
            ++eventodel;
        } else if (evento < getchanceEventoDelantero() + getchanceSuperEventoDelantero()){ 
            chance=50+chancechut(j.getmedia()-p.getmedia()+afinidad(j,p)+8);
            cout << "evento de delantero" << endl;
            ++eventodel;
        }
    }
    int chanceTiroCombinado=0;
    if (rand()%100 < 10){
        string combinado;
        QString name=QString::fromStdString(j.getnombre());
        int k=rand()%100;
        if (k<40) {
            if (balon.e==local){
                int n=rand()%ldel.size();
                while(ldel[n]==name){
                    n=rand()%ldel.size();
                }
                combinado=ldel[n].toStdString();
            } else {
                int n=rand()%vdel.size();
                while(ldel[n]==name){
                    n=rand()%vdel.size();
                }
                combinado=vdel[n].toStdString();
            }
        } else if (k<70){
                if (balon.e==local){
                int n=rand()%lmed.size();
                while(ldel[n]==name){
                    n=rand()%lmed.size();
                }
                combinado=lmed[n].toStdString();
            } else {
                int n=rand()%vmed.size();
                while(vdel[n]==name){
                    n=rand()%vmed.size();
                }
                combinado=vmed[n].toStdString();
            }
        } else if (k<97){
                if (balon.e==local){
                int n=rand()%ldef.size();
                while(ldel[n]==name){
                    n=rand()%ldef.size();
                }
                combinado=ldef[n].toStdString();
            } else {
                int n=rand()%vdef.size();
                while(vdel[n]==name){
                    n=rand()%vdef.size();
                }
                combinado=vdef[n].toStdString();
            }
        } else {
            if (balon.e==local){
                cout << "EVENTO DE GUION " << l.getpor().getnombre() << "sube" << endl;
                combinado=l.getpor().getnombre();
            } else {
                cout << "EVENTO DE GUION " << v.getpor().getnombre() << "sube" << endl;
                combinado=v.getpor().getnombre();
            }
            chanceTiroCombinado=15;
        }
        cout << combinado << " y " << j.getnombre() << " rematan juntos" << endl;
        chanceTiroCombinado+=15;
        chance+=15;
    }
    
    //encadena
    jugador rematador=jugador();
    int veces=0;
    while (rand()%100 < 15 and veces!=4){ 
        ++veces;
        QString name=QString::fromStdString(j.getnombre());
        if (veces!=1) name=QString::fromStdString(rematador.getnombre());
        if (e==local){
            int n=rand()%ldel.size();
            while(ldel[n]==name){
                n=rand()%ldel.size();
            }
            pasarPelota(ldel[n]);
            auto vec=l.getdel();
            for(auto player : vec){
                if (player.getnombre()==ldel[n].toStdString()) rematador=player;
            }
            cout << "encadena " << ldel[n].toStdString() << endl;
        } else {
            int n=rand()%vdel.size();
            while(vdel[n]==name){
                n=rand()%vdel.size();
            }
            pasarPelota(vdel[n]);
            auto vec=v.getdel();
            for(auto player : vec){
                if (player.getnombre()==vdel[n].toStdString()) rematador=player;
            }
            cout << "encadena " << vdel[n].toStdString() << endl;
        }
        
        chance=50+chancechut(j.getmedia()-p.getmedia()+afinidad(rematador,p));
        chance+=10*veces+chanceTiroCombinado;
    }
    
    //salta defensa
    int size=(e==local)? v.getdef().size():l.getdef().size();
    int n=rand()%size;    
    int defevent=rand()%100;
    if (defevent < getchanceSaltarDefender()) { 
        if (chance==100){
        } else {
            jugador d;
            d=(e==local)?v.getdef()[n]:l.getdef()[n];
            if(rematador.getnombre()!=jugador().getnombre()) chancebloqueo(chance,rematador,d,defevent);
            else chancebloqueo(chance,j,d,defevent);
            ultimo=d;
            cout << d.getnombre() << " salta a defender" << endl;

            if (chance<=0) {
                cout << "Bloquea el tiro" << endl;
                balon.j=d;
                balon.count=0;
                balon.posicion=bajo;
                balon.e=(e==local)? visitante:local;
                cambio=true;
                hayPrevPos=false;
                movs.clear();
                destinos.clear();
                if (chance==0 and rand()%100 <60){
                    cout << "Contrataqueeee" << endl;
                    int media=d.getmedia();
                    d.setmedia(media+10);
                    jugador port= (e==local)? l.getpor():v.getpor();
                    chut(d,port,balon.e);
                    d.setmedia(media);
                }
                return;
            }
            
        }
    }

    if (rand()%100<1){ //falla el tiro
        cout << "fraude total, manda el balon fuera" << endl;
        cout << "saque de porteria" << endl;
        balon.j=p;
        balon.count=0;
        balon.posicion=bajo;
        balon.e=(e==local)? visitante:local;
        pasarPelota(QString::fromStdString(p.getnombre()));
        cambio=true;
        hayPrevPos=false;
        return;
    }
    //parada perfecta
    if (rand()%100 < 8) {
        if (chance==100){
            chance=40;
            cout << "Parada perfecta, disputa!" << endl;
        } else {
            chance=0;
            cout << "Parada perfecta" << endl;
        }
    }
    //marca o no
    QString name=QString::fromStdString(p.getnombre());

    if (not animaciones) cout << "chance de gol: " << chance << " numero portero: " << random << endl;
    if (random==99) cout << "PARADA CRITICA, se baja los pantalones y pone el culo, le queda rojo pero la para con mucho estilo" << endl;
    if (random < chance) {
        cout << "gooooooooool" << endl;
        if(e==local) {
            ++gl;
            pasarPelota(name);
            moverItem(pelota,QPointF(posicion[name]->pos().x(), posicion[name]->pos().y() + 15), 1500);
            saquevisitante();
            hayPrevPos=false;
        }
        else {
            ++gv;
            pasarPelota(name);
            moverItem(pelota,QPointF(posicion[name]->pos().x(), posicion[name]->pos().y() - 15), 1500);
            saquelocal();
            hayPrevPos=false;
        }

        movs.clear();
        destinos.clear();

    }
    //la para
    else if (random-chance > 10 or chance==0){
        balon.j=p;
        balon.count=0;
        balon.posicion=bajo;
        balon.e=(e==local)? visitante:local;
        cout << p.getnombre() <<" la para" << endl;
        pasarPelota(QString::fromStdString(p.getnombre()));
        cambio=true;
        hayPrevPos=false;
        
    }//despeja
    else {
        if (rand()%100 < 40){
            pasarPelota(QString::fromStdString(p.getnombre()));
            if (e==local) moverItem(pelota,QPointF(posicion[name]->pos().x()-200, posicion[name]->pos().y() - 15), 1000);
            else moverItem(pelota,QPointF(posicion[name]->pos().x()-200, posicion[name]->pos().y() + 15), 1000);
            corner(e);
            return;
        }
        int defensas= (e==local)?v.getdef().size():l.getdef().size();
        int delanteros= (e==local)?l.getdel().size():v.getdel().size();
        int t=defensas+delanteros;
        int x=rand()%t;
        if (x < defensas) {
            jugador receptor=(e==local)?v.getdef()[x]:l.getdef()[x];
            balon.j=receptor;
            balon.count=0;
            balon.posicion=bajo;
            balon.e=(e==local)? visitante:local;
            cout << p.getnombre() <<" la despeja" << endl;
            pasarPelota(QString::fromStdString(p.getnombre()));
            cout <<"la recibe " << receptor.getnombre() << endl;
            pasarPelota(QString::fromStdString(receptor.getnombre()));
            cambio=true;
            hayPrevPos=false;
        } else {
            jugador receptor=(e==local)? l.getdel()[x-defensas]:v.getdel()[x-defensas];
            balon.j=receptor;
            balon.posicion=alto;
            balon.e=e;
            cout << p.getnombre() <<" la despeja" << endl;
            pasarPelota(QString::fromStdString(p.getnombre()));
            cout <<"la recibe " << receptor.getnombre() << endl;
            pasarPelota(QString::fromStdString(receptor.getnombre()));
            hayPrevPos=false;
        }
    }
}
//bloqueo
void partido::chancebloqueo(int &chance, jugador &j, jugador &d, int evento){
    if(evento<getchanceSuperEventoDefensa()){ //chance a ponderar
        cout << "SUPEREVENTO de defensa" << endl;
        chance=0;
        ++eventodef;
    } else if (evento<getchanceEventoDefensa()+getchanceSuperEventoDefensa()){ //chance a ponderar
        cout << "evento de defensa" << endl;
        ++eventodef;
        chance-=chancereduction(j.getmedia(),d.getmedia()+afinidad(j,d)+8);
    } else {
        chance-=chancereduction(j.getmedia(),d.getmedia()+afinidad(j,d));
    }
}

void partido::corner(Tequipo e){
    wait(1000);
    int r=20;
    if (e==local) {
        QPointF pos = QPointF(0+r,700-r-10);
        QString sacador = QString::fromStdString(l.getmid()[0].getnombre());
        cout << "corner, saca " << l.getmid()[0].getnombre() << endl;
        int mediaS=l.getmid()[0].getmedia();
        int mediaP=v.getpor().getmedia();
        posicion[sacador]->setPos(pos);
        pelota->setPos(pos);
        balon.j=l.getmid()[0];
        int accion=rand()%100;
        if (accion < 5){        //gol olimpico?
            jugador por=v.getpor();
            if (rand()%100 < 50+chancechut(mediaS-mediaP+12)){ //golaso olimpico
                ++gl;
                pasarPelota(QString::fromStdString(por.getnombre()));
                moverItem(pelota,QPointF(pelota->pos().x(), pelota->pos().y() + 15), 1500);
                cout << "GOOOOOOL OLIMPICO" << endl;
                saquevisitante();
                hayPrevPos=false;
            } else {
                balon.j=por;
                balon.count=0;
                balon.posicion=bajo;
                balon.e=(e==local)? visitante:local;
                cout << por.getnombre() <<" la para, sadge" << endl;
                pasarPelota(QString::fromStdString(por.getnombre()));
                cambio=true;
                hayPrevPos=false;
            }
        } else if (accion < 75){
            balon.count=5;
            pasedel(e);
        } else {
            balon.count=5;
            pasemed(e);
        }
    } else {
        QPointF pos = QPointF(0+r,0+r+10);
        QString sacador = QString::fromStdString(v.getmid()[0].getnombre());
        cout << "corner, saca " << v.getmid()[0].getnombre() << endl;
        int mediaS=v.getmid()[0].getmedia();
        int mediaP=l.getpor().getmedia();
        posicion[sacador]->setPos(pos);
        pelota->setPos(pos);
        balon.j=v.getmid()[0];
        int accion=rand()%100;
        if (accion < 5){        //gol olimpico?
            jugador por=l.getpor();
            if (rand()%100 < 50+chancechut(mediaS-mediaP+12)){ //golaso olimpico
                ++gv;
                pasarPelota(QString::fromStdString(por.getnombre()));
                moverItem(pelota,QPointF(pelota->pos().x(), pelota->pos().y() - 15), 1500);
                cout << "GOOOOOOL OLIMPICO" << endl;
                saquelocal();
                hayPrevPos=false;
            } else {
                balon.j=por;
                balon.count=0;
                balon.posicion=bajo;
                balon.e=(e==local)? visitante:local;
                cout << por.getnombre() <<" la para, sadge" << endl;
                pasarPelota(QString::fromStdString(por.getnombre()));
                cambio=true;
                hayPrevPos=false;
            }
        } else if (accion < 75){
            balon.count=5;
            pasedel(e);
        } else {
            balon.count=5;
            pasemed(e);
        }
    }
}

int partido::getchancetirar(){
    if (balon.e==local) return 5*ldel.size();
    else return 5*vdel.size();
}

int partido::getchanceTiroMediocentro(){
    if (balon.e==local) return 2*ldel.size();
    else return 2*vdel.size();
}

int partido::getchanceCortarPase(){
    if (balon.e==local) return 12-2*lmed.size();
    else return 12-2*vmed.size();
}

int partido::getchanceEventoMedio(){
    if (balon.e==local) return 6*lmed.size();
    else return 6*vmed.size();
}

int partido::getchanceSuperEventoMedio(){
    if (balon.e==local) return 2*lmed.size();
    else return 2*vmed.size();
}

int partido::getchanceEventoDelantero(){
    if (balon.e==local) return 5*ldel.size();
    else return 5*vdel.size();
}

int partido::getchanceSuperEventoDelantero(){
    if (balon.e==local) return 1.5*ldel.size();
    else return 1.5*vdel.size();
}

int partido::getchanceSaltarDefender(){
    if (balon.e==local) return 10*vdef.size();
    else return 10*ldef.size();
}

int partido::getchanceEventoDefensa(){
    if (balon.e==local) return 5*vdef.size();
    else return 5*ldef.size();
}

int partido::getchanceSuperEventoDefensa(){
    if (balon.e==local) return 1.5*vdef.size();
    else return 1.5*ldef.size();
}

int partido::chancereduction(int a, int d){
    int diff=d-a;
    if (diff <= -15) return 10;
    else if (diff == -14) return 11;
    else if (diff == -13) return 12;
    else if (diff == -12) return 12;
    else if (diff == -11) return 13;
    else if (diff == -10) return 14;
    else if (diff == -9) return 15;
    else if (diff == -8) return 16;
    else if (diff == -7) return 18;
    else if (diff == -6) return 20;
    else if (diff == -5) return 22;
    else if (diff == -4) return 25;
    else if (diff == -3) return 28;
    else if (diff == -2) return 31;
    else if (diff == -1) return 35;
    else if (diff == 0) return 40;
    else if (diff == 1) return 45;
    else if (diff == 2) return 49;
    else if (diff == 3) return 53;
    else if (diff == 4) return 57;
    else if (diff == 5) return 61;
    else if (diff == 6) return 64;
    else if (diff == 7) return 67;
    else if (diff == 8) return 69;
    else if (diff == 9) return 71;
    else if (diff == 10) return 73;
    else if (diff == 11) return 75;
    else if (diff == 12) return 76;
    else if (diff == 13) return 77;
    else if (diff == 14) return 78;
    else if (diff >= 15) return 79;

    return 40;
}
//se comprueba si j esta a favor de tipo contra p
int partido::afinidad(jugador &j, jugador &p){
    int x=4;
    if (j.gettipo()==aire and p.gettipo()==bosque) return -x;
    else if (j.gettipo()==aire and p.gettipo()==montaña) return +x;
    else if (j.gettipo()==bosque and p.gettipo()==fuego) return -x;
    else if (j.gettipo()==bosque and p.gettipo()==aire) return +x;
    else if (j.gettipo()==fuego and p.gettipo()==montaña) return -x;
    else if (j.gettipo()==fuego and p.gettipo()==bosque) return +x;
    else if (j.gettipo()==montaña and p.gettipo()==aire) return -x;
    else if (j.gettipo()==montaña and p.gettipo()==fuego) return +x;
    else return 0;
}
//segun la puntuacion de diferencia se calcula la probabilidad de gol
int partido::chancechut(int diff) {
    int x=abs(diff); //chance a ponderar (meter nerf si expulsado)
    double r;
    if (x==0) r=0;
    else if (x==1) r=5;
    else if (x==2) r=10;
    else if (x==3) r=15;
    else if (x==4) r=20;
    else if (x==5) r=24;
    else if (x==6) r=28;
    else if (x==7) r=32;
    else if (x==8) r=35;
    // 50.0 / (1.0 + exp(-0.6 * (x - 5.0)));
    else r = 50.0 / (1.0 + exp(-0.502 * (x - 6.714)));
    if (diff<0) r=-r;
    if(balon.e==local and gl-gv>=2) {
        r=r-5*(gl-gv);
    }
    else if (balon.e==visitante and gv-gl>=2){
        r=r-5*(gv-gl);
    }
    return r;
}
//segun la puntuacion de diferencia se calcula la probabilidad de regate
int partido::chancedisputa(int diff){
    int x=abs(diff); //chance a ponderar (meter nerf si expulsado)
    double r;
    if (x==0) r=0;
    else if (x==1) r=3;
    else if (x==2) r=6;
    else if (x==3) r=9;
    else if (x==4) r=12;
    else if (x==5) r=14;
    else if (x==6) r=16;
    else if (x==7) r=18;
    else if (x==8) r=20;
    //25.0 / (1.0 + std::exp(-0.8 * (x - 9.3)));
    else r = 25.0 - 5.0 * std::exp(-0.305 * (x - 8.0));
    if (diff<0) r=-r;
    if (balon.e==local and l.rojas!=0) r-=l.rojas*10;
    if (balon.e==local and v.rojas!=0) r+=l.rojas*10;
    if (balon.e==visitante and v.rojas!=0) r-=v.rojas*10;
    if (balon.e==visitante and l.rojas!=0) r+=v.rojas*10;
    return r;
}
//saca el equipo local (situacion inicial)
void partido::saquelocal(){
    saque=true;
    this->balon.j = l.getdel()[0];
    this->balon.e=local;
    this->balon.posicion=medio;
    balon.count=0;
    cout << balon.j.getnombre() << " saca de centro" << endl;
    initialpos();
    QPointF prev=posicion[QString::fromStdString(balon.j.getnombre())]->pos();
    moverItem(posicion[QString::fromStdString(balon.j.getnombre())],pelota->pos(),10);
    movs.append(posicion[QString::fromStdString(balon.j.getnombre())]);
    destinos.append(prev);
    cambio=true;
    pasedel(balon.e);
}
//saca el equipo visitante (situacion de media parte)
void partido::saquevisitante(){
    saque=true;
    this->balon.j = v.getdel()[0];
    this->balon.e=visitante;
    this->balon.posicion=medio;
    balon.count=0;
    cout << balon.j.getnombre() << " saca de centro" << endl;
    initialpos();
    QPointF prev=posicion[QString::fromStdString(balon.j.getnombre())]->pos();
    moverItem(posicion[QString::fromStdString(balon.j.getnombre())],pelota->pos(),10);
    movs.append(posicion[QString::fromStdString(balon.j.getnombre())]);
    destinos.append(prev);
    moverItem(pelota,pelota->pos(),1000);
    cambio=true;
    pasedel(balon.e);
}
//se mira de forma aleatoria segun el numero de jugadas si el equipo atacante sube de posicion
void partido::cambioaltura(){
    int random= rand()%100;
        if (25*balon.count > random and balon.posicion!=alto) {      //cambia de altura
            if (balon.posicion==bajo) balon.posicion=medio;
            else if (balon.posicion==medio) balon.posicion=alto;
            balon.count=0;
            cambio=true;
        } else ++balon.count;
}
//se añade jugador al equipo local
void partido::addLocal(string n, int m, string a, string p){
    tipo af=montaña;
    if (a=="montaña") af=montaña;
    else if (a=="bosque") af=bosque;
    else if (a=="fuego") af=fuego;
    else if (a=="aire") af=aire;

    if (p=="delantero") l.addDel(m,af,n);
    else if (p=="mediocentro") l.addMid(m,af,n);
    else if (p=="defensa") l.addDef(m,af,n);
    else if (p=="portero") l.addPor(m,af,n);
}
//se añade jugador al equipo visitante
void partido::addVisitante(string n, int m, string a, string p){
    tipo af=montaña;
    if (a=="montaña") af=montaña;
    else if (a=="bosque") af=bosque;
    else if (a=="fuego") af=fuego;
    else if (a=="aire") af=aire;
    else cout << "no afinidad" << endl;
    if (p=="delantero") v.addDel(m,af,n);
    else if (p=="mediocentro") v.addMid(m,af,n);
    else if (p=="defensa") v.addDef(m,af,n);
    else if (p=="portero") v.addPor(m,af,n);
    else cout << "no pos" << endl;
}
//se borra jugador al equipo local
void partido::borrarVisitante(string &n){
    v.borrar(n);
}
//se borra jugador al equipo visitante
void partido::borrarLocal(string &n){
    l.borrar(n);
}
//se borra todo el equipo local
void partido::cleanL(){
    l=equipo();
}
//se borra todo el equipo visitante
void partido::cleanV(){
    v=equipo();
}

void partido::setseed(QString& s){
    if (s!="") this->seed=s.toInt();
    else this->seed=-1;
}

void partido::setanimaciones(bool a){
    animaciones=a;
}
//se linkea el partido con la escena de la interfaz
void partido::setscene(QGraphicsScene* escena){
    scene=escena;
}
//se linkea la pelota con la pelota dibujada
void partido::setpelota(QGraphicsEllipseItem* pel){
    pelota=pel;
}

void partido::setMyForm(MyForm* m){
    myForm=m;
}
//se mueve el item (jugador o pelota)
void partido::moverItem(QGraphicsItem* item, QPointF destino, int duracion)
{
    if(not animaciones) return;
    if (!item) return;

    animCancelada = false;

    QPointF inicio = item->pos();

    anim = new QVariantAnimation();
    anim->setDuration(duracion);
    anim->setStartValue(inicio);
    anim->setEndValue(destino);

    loop = new QEventLoop();

    QObject::connect(anim, &QVariantAnimation::valueChanged, anim, [this, item](const QVariant &valor) {
        if (!animCancelada && item) {
            item->setPos(valor.toPointF());
        } else loop->quit();
    });
    QObject::connect(anim, &QObject::destroyed, loop, &QEventLoop::quit);
    QObject::connect(anim, &QVariantAnimation::finished, loop, &QEventLoop::quit);

    anim->start();
    loop->exec();

    delete anim;
    anim = nullptr;
    delete loop;
    loop = nullptr;
}
//se detiene el partido
void partido::pararAnimacion(){
    animCancelada = true;
    if (anim) {
        anim->stop();
        anim->disconnect(); // Desconecta cualquier lambda colgada
    }
    if (loop and loop->isRunning()) loop->quit();
    anim = nullptr;
    loop = nullptr;
    movs.clear();
    destinos.clear();
}
//se pasa la pelota a un jugador
void partido::pasarPelota(const QString& a) {
    if (animaciones){
    if (posicion[a]==NULL) return;
    QPointF destino = posicion[a]->pos();
    moverItem(pelota, destino, 1500);
    }
    //movs.append(pelota);
    //destinos.append(destino);
    //moverVarios(movs, destinos, 1500);
}
//se establece uqe tipo de jugador local se va a crear (posicion del circulito en la pantalla)
void partido::pintaLocal(QString pos, QString n){
    int altura=20;
    if (pos=="defensa") {
        altura=100;
        for (auto j:ldef){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        ldef.push_back(n);
        int i=1;
        for (auto j:ldef){
            agregarJugador(j, i*anchoCampo/(1+ldef.size()), altura, Qt::red);
            ++i;
        }
    }
    else if (pos=="mediocentro") {
        altura=200;
        for (auto j:lmed){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        lmed.push_back(n);
        int i=1;
        for (auto j:lmed){
            agregarJugador(j, i*anchoCampo/(1+lmed.size()), altura, Qt::red);
            ++i;
        }
    }
    else if (pos=="delantero") {
        altura=300;
        for (auto j:ldel){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        ldel.push_back(n);
        int i=1;
        for (auto j:ldel){
            agregarJugador(j, i*anchoCampo/(1+ldel.size()), altura, Qt::red);
            ++i;
        }
    }
    else if (pos=="portero") {
        agregarJugador(n, anchoCampo/2, altura, Qt::red);
    }
}
//se establece uqe tipo de jugador visitante se va a crear (posicion del circulito en la pantalla)
void partido::pintaVisitante(QString pos, QString n){
    int altura=670;
    if (pos=="defensa") {
        altura=600;
        for (auto j:vdef){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        vdef.push_back(n);
        int i=1;
        for (auto j:vdef){
            agregarJugador(j, i*anchoCampo/(1+vdef.size()), altura, Qt::blue);
            ++i;
        }
    }
    else if (pos=="mediocentro") {
        altura=500;
        for (auto j:vmed){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        vmed.push_back(n);
        int i=1;
        for (auto j:vmed){
            agregarJugador(j, i*anchoCampo/(1+vmed.size()), altura, Qt::blue);
            ++i;
        }
    }
    else if (pos=="delantero") {
        altura=400;
        for (auto j:vdel){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        vdel.push_back(n);
        int i=1;
        for (auto j:vdel){
            agregarJugador(j, i*anchoCampo/(1+vdel.size()), altura, Qt::blue);
            ++i;
        }
    }
    else if (pos=="portero") {
        agregarJugador(n, anchoCampo/2, altura, Qt::blue);
    }
}
//se borra el item del jugador local (ciruculito en la pantalla)
void partido::delLocal(QString pos, QString n){
    int altura=20;
    if (pos=="defensa") {
        altura=100;
        for (auto j:ldef){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        ldef.erase(remove(ldef.begin(), ldef.end(), n), ldef.end());
        int i=1;
        for (auto j:ldef){
            agregarJugador(j, i*anchoCampo/(1+ldef.size()), altura, Qt::red);
            ++i;
        }
    }
    else if (pos=="mediocentro") {
        altura=200;
        for (auto j:lmed){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        lmed.erase(remove(lmed.begin(), lmed.end(), n), lmed.end());
        int i=1;
        for (auto j:lmed){
            agregarJugador(j, i*anchoCampo/(1+lmed.size()), altura, Qt::red);
            ++i;
        }
    }
    else if (pos=="delantero") {
        altura=300;
        for (auto j:ldel){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        ldel.erase(remove(ldel.begin(), ldel.end(), n), ldel.end());
        int i=1;
        for (auto j:ldel){
            agregarJugador(j, i*anchoCampo/(1+ldel.size()), altura, Qt::red);
            ++i;
        }
    }
    else if (pos=="portero") {
        scene->removeItem(posicion[n]);
        delete posicion[n];
    }
    posicion.erase(n);
}
//se borra el item del jugador visitante (ciruculito en la pantalla)
void partido::delVisitante(QString pos, QString n){
    int altura=670;
    if (pos=="defensa") {
        altura=600;
        for (auto j:vdef){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        vdef.erase(remove(vdef.begin(), vdef.end(), n), vdef.end());
        int i=1;
        for (auto j:vdef){
            agregarJugador(j, i*anchoCampo/(1+vdef.size()), altura, Qt::blue);
            ++i;
        }
    }
    else if (pos=="mediocentro") {
        altura=500;
        for (auto j:vmed){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        vmed.erase(remove(vmed.begin(), vmed.end(), n), vmed.end());
        int i=1;
        for (auto j:vmed){
            agregarJugador(j, i*anchoCampo/(1+vmed.size()), altura, Qt::blue);
            ++i;
        }
    }
    else if (pos=="delantero") {
        altura=400;
        for (auto j:vdel){
            scene->removeItem(posicion[j]);
            delete posicion[j];
        }
        vdel.erase(remove(vdel.begin(), vdel.end(), n), vdel.end());
        int i=1;
        for (auto j:vdel){
            agregarJugador(j, i*anchoCampo/(1+vdel.size()), altura, Qt::blue);
            ++i;
        }
    }
    else if (pos=="portero") {
        scene->removeItem(posicion[n]);
        delete posicion[n];    
    }
    posicion.erase(n);
}
//se pinta un jugador en la posicion dada (x,y)
void partido::agregarJugador(const QString &nombre, int x, int y, QColor color){
 const int radioJugador = 20;

    // Crear elementos SIN agregarlos a la escena todavía
    QGraphicsEllipseItem *cuerpo = new QGraphicsEllipseItem(-radioJugador / 2, -radioJugador / 2, radioJugador, radioJugador);
    cuerpo->setBrush(QBrush(color));
    cuerpo->setPen(QPen(Qt::black));

    QGraphicsTextItem *texto = new QGraphicsTextItem(nombre);
    texto->setDefaultTextColor(Qt::white);
    texto->setPos(-texto->boundingRect().width() / 2, 5);  // debajo del círculo

    // Crear grupo con ambos elementos
    QGraphicsItemGroup *jugador = scene->createItemGroup({cuerpo, texto});

    // Posicionar el grupo completo
    jugador->setPos(x, y);
    jugador->setZValue(1);
    posicion[nombre]=jugador;
}
//se hacen todas las animaciones dentro de destinos e items
void partido::moverVarios(QList<QGraphicsItem *> &items, QList<QPointF> &destinos, int duracionMs) {
    if(animaciones){
        if (items.size() != destinos.size()) return;
        else if (items.size()==0) return;
        QEventLoop loop;
        int animacionesPendientes = items.size();

        QList<QVariantAnimation *> anims;

        for (int i = 0; i < items.size(); ++i) {
            auto anim = new QVariantAnimation;
            anim->setDuration(duracionMs);
            anim->setStartValue(items[i]->pos());
            anim->setEndValue(destinos[i]);

            QObject::connect(anim, &QVariantAnimation::valueChanged,
                            [item = items[i]](const QVariant &valor) {
                                item->setPos(valor.toPointF());
                            });

            QObject::connect(anim, &QVariantAnimation::finished,
                            [&]() {
                                animacionesPendientes--;
                                if (animacionesPendientes == 0) {
                                    loop.quit();
                                }
                            });
            anim->start();
            anims.append(anim);
        }

        loop.exec(); // Espera hasta que todas terminen

        // Limpieza
        qDeleteAll(anims);
        destinos = QList<QPointF> ();
        items = QList<QGraphicsItem*> (); 
    }
}
//posicion de los jugadores cuando el local esta cerca de la porteria
void partido::altoLocal(){
int altura=300;
QString n=QString::fromStdString(balon.j.getnombre());
int balonpos=0;
    int i=1;
    for(auto j : ldef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=450;
    for(auto j : lmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+lmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=575;
    for(auto j : ldel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=375;
    for(auto j : vdel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=500;
    for(auto j : vmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=625;
    for(auto j : vdef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    movs.append(pelota);
    destinos.append(QPointF(pelota->pos().x(), balonpos));
    moverVarios(movs,destinos,1500);
}
//posicion de los jugadores cuando el local esta en mediocampo
void partido::medioLocal(){
int altura=125;
QString n=QString::fromStdString(balon.j.getnombre());
int balonpos=0;
    int i=1;
    for(auto j : ldef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=250;
    for(auto j : lmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+lmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=375;
    for(auto j : ldel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=175;
    for(auto j : vdel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=300;
    for(auto j : vmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=450;
    for(auto j : vdef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    movs.append(pelota);
    destinos.append(QPointF(pelota->pos().x(), balonpos));
    moverVarios(movs,destinos,1500);
}
//posicion de los jugadores cuando el local esta en su porteria
void partido::bajoLocal(){
int altura=75;
QString n=QString::fromStdString(balon.j.getnombre());
int balonpos=posicion[n]->pos().y();
    int i=1;
    for(auto j : ldef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    
    i=1;
    altura=200;
    for(auto j : lmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+lmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=325;
    for(auto j : ldel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    
    i=1;
    altura=125;
    for(auto j : vdel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=250;
    for(auto j : vmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=400;
    for(auto j : vdef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    movs.append(pelota);
    destinos.append(QPointF(pelota->pos().x(), balonpos));
    moverVarios(movs,destinos,1500);
}
//posicion de los jugadores cuando el local esta cerca de la porteria
void partido::altoVisitante(){
    bajoLocal();
}
//posicion de los jugadores cuando el visitante esta en mediocampo
void partido::medioVisitante(){
int altura=250;
QString n=QString::fromStdString(balon.j.getnombre());
int balonpos=0;
    int i=1;
    for(auto j : ldef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=400;
    for(auto j : lmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+lmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=525;
    for(auto j : ldel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=325;
    for(auto j : vdel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=450;
    for(auto j : vmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=575;
    for(auto j : vdef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    movs.append(pelota);
    destinos.append(QPointF(pelota->pos().x(), balonpos));
    moverVarios(movs,destinos,1500);
}
//posicion de los jugadores cuando el visitante esta en su porteria
void partido::bajoVisitante(){
 int altura=300;
    QString n=QString::fromStdString(balon.j.getnombre());
    int balonpos=670;
    int i=1;
    for(auto j : ldef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=450;
    for(auto j : lmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+lmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=575;
    for(auto j : ldel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+ldel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=375;
    for(auto j : vdel){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdel.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=500;
    for(auto j : vmed){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vmed.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    i=1;
    altura=625;
    for(auto j : vdef){
        movs.append(posicion[j]);
        destinos.append(QPointF(i*anchoCampo/(1+vdef.size()), altura));
        ++i;
        if (n==j) balonpos=altura;
    }
    movs.append(pelota);
    destinos.append(QPointF(pelota->pos().x(), balonpos));
    moverVarios(movs,destinos,1500);
}
//posicion inicial de los jugadores (cada equipo en su campo)
void partido::initialpos(){
    pelota->setPos(200,350);
    int altura=100;
    int i=1;
    for(auto j : ldef){
        posicion[j]->setPos(i*anchoCampo/(1+ldef.size()), altura);
        ++i;
    }
    i=1;
    altura=200;
    for(auto j : lmed){
        posicion[j]->setPos(i*anchoCampo/(1+lmed.size()), altura);
        ++i;
    }
    i=1;
    altura=300;
    for(auto j : ldel){
        posicion[j]->setPos(i*anchoCampo/(1+ldel.size()), altura);
        ++i;
    }
    i=1;
    altura=400;
    for(auto j : vdel){
        posicion[j]->setPos(i*anchoCampo/(1+vdel.size()), altura);
        ++i;
    }
    i=1;
    altura=500;
    for(auto j : vmed){
        posicion[j]->setPos(i*anchoCampo/(1+vmed.size()), altura);
        ++i;
    }
    i=1;
    altura=600;
    for(auto j : vdef){
        posicion[j]->setPos(i*anchoCampo/(1+vdef.size()), altura);
        ++i;
    }
}
//se crea animacion de regate
void partido::pintaregate(jugador &a, jugador &d, bool win){
    QString at=QString::fromStdString(a.getnombre());
    QString def=QString::fromStdString(d.getnombre());
    int direccion=(balon.e==local)? 1:-1;
    if (win) posicion[at]->setZValue(9); 
    else posicion[def]->setZValue(9);
    QPointF prevposDef=posicion[def]->pos();
    prevposAt=posicion[at]->pos();

    if ((a.getpos()==delantero and d.getpos()==defensa)
    or (a.getpos()==mediocentro and d.getpos()==mediocentro) 
    or (a.getpos()==mediocentro and d.getpos()==defensa)
    or (a.getpos()==defensa and d.getpos()==delantero)) {
        
        if (posicion[at]->pos().x() < 200){
            movs.append(posicion[at]);
            destinos.append(QPointF(posicion[at]->pos().x()+25,posicion[at]->pos().y()+25*direccion));
            movs.append(posicion[def]);
            destinos.append(QPointF(posicion[at]->pos().x()+25,posicion[at]->pos().y()+25*direccion));
            movs.append(pelota);
            destinos.append(QPointF(posicion[at]->pos().x()+25,posicion[at]->pos().y()+25*direccion));
        } else {
            movs.append(posicion[at]);
            destinos.append(QPointF(posicion[at]->pos().x()-25,posicion[at]->pos().y()+25*direccion));
            movs.append(posicion[def]);
            destinos.append(QPointF(posicion[at]->pos().x()-25,posicion[at]->pos().y()+25*direccion));
            movs.append(pelota);
            destinos.append(QPointF(posicion[at]->pos().x()-25,posicion[at]->pos().y()+25*direccion));
        }

    } else {
        movs.append(posicion[def]);
        destinos.append(posicion[at]->pos());
    }
    moverVarios(movs,destinos,1500);
    if (win and not hayPrevPos){
        movs.append(posicion[def]);
        destinos.append(prevposDef);
        hayPrevPos=true;
    } else if (not win){
        movs.append(posicion[at]);
        destinos.append(prevposAt);
    }
}