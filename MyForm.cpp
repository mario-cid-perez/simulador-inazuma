#include "MyForm.h"
#include "QTextEditStream.h"
void MyForm::agregarJugador(const QString &nombre, int x, int y, QColor color) {
    p.agregarJugador(nombre,x,y,color);
}

MyForm::MyForm(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyForm)
{
    ui->setupUi(this);
    p = partido();
    p.setMyForm(this);
    textEditStreamBuf = new QTextEditStream(ui->Out,"game_log.txt");
    std::cout.rdbuf(textEditStreamBuf);
    connect(ui->importLocal, &QPushButton::clicked, this, &MyForm::on_btnAddTeam_clickedL);
    connect(ui->importVisitante, &QPushButton::clicked, this, &MyForm::on_btnAddTeam_clickedV);
    connect(ui->pause, &QPushButton::clicked, this, &MyForm::togglePause);
    connect(ui->generar, &QPushButton::clicked, this, &MyForm::start);
    QGraphicsScene *sceneaux = new QGraphicsScene(this);
    ui->game->setScene(sceneaux);
    p.setscene(sceneaux);
    scene=sceneaux;

    crearcampo();
    crearBalon(200,350);
    p.setpelota(pelota);
}

void MyForm::crearBalon(int x, int y) {
    const int radio = 5;

    pelota = scene->addEllipse(
        -radio, -radio, radio * 2, radio * 2,
        QPen(Qt::black),
        QBrush(Qt::white)
    );

    pelota->setZValue(10);     // Poner encima de los jugadores
    pelota->setPos(x, y);      // Posición inicial
}

void MyForm::crearcampo(){
    // Dibujar campo (rectángulo verde)
    scene->addRect(0, 0, anchoCampo, altoCampo, QPen(Qt::white), QBrush(Qt::darkGreen));

    // Línea central (horizontal)
    scene->addLine(0, altoCampo / 2, anchoCampo, altoCampo / 2, QPen(Qt::white));

    // Círculo central
    int radioCirculo = 50;
    scene->addEllipse(anchoCampo / 2 - radioCirculo,
                    altoCampo / 2 - radioCirculo,
                    radioCirculo * 2,
                    radioCirculo * 2,
                    QPen(Qt::white));

    // Punto de penalti superior
    scene->addEllipse(anchoCampo / 2 - 3, altoCampo * 0.1 - 3, 6, 6, QPen(Qt::white), QBrush(Qt::white));

    // Punto de penalti inferior
    scene->addEllipse(anchoCampo / 2 - 3, altoCampo * 0.9 - 3, 6, 6, QPen(Qt::white), QBrush(Qt::white));

    // 🥅 ÁREA DE PENALTI SUPERIOR
    int anchoArea = 200;
    int altoArea = 100;
    scene->addRect((anchoCampo - anchoArea) / 2, 0, anchoArea, altoArea, QPen(Qt::white));

    // 🥅 ÁREA DE PENALTI INFERIOR
    scene->addRect((anchoCampo - anchoArea) / 2, altoCampo - altoArea, anchoArea, altoArea, QPen(Qt::white));

    // 🥅 PORTERÍA SUPERIOR
    scene->addLine(anchoCampo * 0.4, 3, anchoCampo * 0.6, 3, QPen(Qt::white, 3));

    // 🥅 PORTERÍA INFERIOR (como línea)
    scene->addLine(anchoCampo * 0.4, altoCampo-3, anchoCampo * 0.6, altoCampo-3, QPen(Qt::white, 3));

    // Ajuste de tamaño del QGraphicsView (opcional)
    ui->game->setFixedSize(anchoCampo + 10, altoCampo + 10);
}

MyForm::~MyForm()
{
    p.pararAnimacion();
    std::cout.rdbuf(oldCoutBuf);
    delete textEditStreamBuf;
    delete ui;
}

void MyForm::cerrar()
{
    p.pararAnimacion();
    QCoreApplication::quit();
}

void MyForm::closeEvent(QCloseEvent *event)
{
    cerrar();  // 👈 TU función personalizada

    event->accept(); // permite que la ventana se cierre
}

void MyForm::addLocal(){

    QString a=ui->afinidad->currentText();
    QString n=ui->nombre->text();
    if (n=="") return;
    QString pos=ui->BoxPos->currentText();
    int m = ui->media->value();
    QString texto = QString("%1 - %2 - %3 - %4")
                    .arg(n)
                    .arg(m)
                    .arg(a)
                    .arg(pos);
    p.addLocal(n.toStdString(),m,a.toStdString(),pos.toStdString());
    ui->eLocal->addItem(texto);
    p.pintaLocal(pos, n);
}

void MyForm::addVisitante(){
    QString a=ui->afinidad->currentText();
    QString n=ui->nombre->text();
    if (n=="") return;
    QString pos=ui->BoxPos->currentText();
    int m = ui->media->value();
    QString texto = QString("%1 - %2 - %3 - %4")
                    .arg(n)
                    .arg(m)
                    .arg(a)
                    .arg(pos);
    p.addVisitante(n.toStdString(),m,a.toStdString(),pos.toStdString());
    ui->eVisitante->addItem(texto);
    p.pintaVisitante(pos, n);
}

void MyForm::pintaInicial(){

}

void MyForm::restart(){
    QString program = QCoreApplication::applicationFilePath();
    QStringList arguments = QCoreApplication::arguments();

    QProcess::startDetached(program, arguments);
    cerrar();
}

void MyForm::start(){
    ui->Out->clear();
    textEditStreamBuf->clearLog();
    writeTeams();
    ui->Out->clear();
    enPausa = false;
    if (pausaLoop) {
        pausaLoop->quit();
        pausaLoop = nullptr;
    }
    pintaInicial();
    QString seed=ui->seed->text();
    p.setseed(seed);
    p.setanimaciones(ui->animaciones->isChecked());
    ++trys;
    p.start(this, trys);
    cout << endl;
    string e1=p.l.getname();
    string e2=p.v.getname();

    // Crear carpeta logs si no existe
    QDir dir;
    if (!dir.exists("logs")) {
        dir.mkdir("logs");
    }

    // Nombre del archivo
    QString nombreArchivo =
        QString::fromStdString(e1) + " vs " +
        QString::fromStdString(e2) + ".txt";

    QString destino = "logs/" + nombreArchivo;

    // Copiar game_log.txt
    QFile::remove(destino); // por si ya existe
    if (!QFile::copy("game_log.txt", destino)) {
        qDebug() << "Error copiando el log a:" << destino;
    }
    //QPointF actual = posicion["samford"]->pos();
    //moverItem(posicion["samford"], QPointF(actual.x(), actual.y() + 100), 1500);

}

void MyForm::writeTeams(){
    auto set = p.l.getdel();
    cout << "local" << endl;
    for(jugador x : set){
        cout << x.getnombre() << " - " << x.getmedia() << endl;
    }
    set = p.l.getmid();
    for(jugador x : set){
        cout << x.getnombre() << " - " << x.getmedia() << endl;
    }
    set = p.l.getdef();
    for(jugador x : set){
        cout << x.getnombre() << " - " << x.getmedia() << endl;
    }
    cout << p.l.getpor().getnombre() << " - " << p.l.getpor().getmedia() << endl << endl;

    cout << "visitante" << endl;
    set = p.v.getdel();
    for(jugador x : set){
        cout << x.getnombre() << " - " << x.getmedia() << endl;
    }
    set = p.v.getmid();
    for(jugador x : set){
        cout << x.getnombre() << " - " << x.getmedia() << endl;
    }
    set = p.v.getdef();
    for(jugador x : set){
        cout << x.getnombre() << " - " << x.getmedia() << endl;
    }
    cout << p.v.getpor().getnombre() << " - " << p.v.getpor().getmedia() << endl << endl << endl;
}

void MyForm::borrar(){
    QListWidgetItem* item = ui->eLocal->currentItem();
    if (ui->eLocal->selectionModel()->hasSelection() && item){
        QString texto = item->text();
        int n=0;
        string name;
        while(texto[n]!='-'){
            name.push_back(texto.toStdString()[n]);
            ++n;
        } name.pop_back();
        p.borrarLocal(name);
        ui->eLocal->takeItem(ui->eLocal->row(item));
        ui->eLocal->clearSelection();
        QString nombre=QString::fromStdString(name);
        int i=0;
        QString pos;
        while(n<texto.size()){
            if (i==3 and texto[n]!=' '){
                pos.push_back(texto[n]);
            } else if (texto[n]=='-') ++i;
            ++n;
        }
        p.delLocal(pos,nombre);
    } else if (ui->eVisitante->selectionModel()->hasSelection()){
        item = ui->eVisitante->currentItem();
        QString texto = item->text();
        int n=0;
        string name;
        while(texto[n]!='-'){
            name.push_back(texto.toStdString()[n]);
            ++n;
        } name.pop_back();
        p.borrarVisitante(name);
        ui->eVisitante->takeItem(ui->eVisitante->row(ui->eVisitante->currentItem()));
        ui->eVisitante->clearSelection();
        QString nombre=QString::fromStdString(name);
        int i=0;
        QString pos;
        while(n<texto.size()){
            if (i==3 and texto[n]!=' '){
                pos.push_back(texto[n]);
            } else if (texto[n]=='-') ++i;
            ++n;
        }
        p.delVisitante(pos,nombre);
    }
}

void MyForm::on_btnAddTeam_clickedL()
{
    char c='l';
    selectorVentana = new SelectTeam(nullptr,c,p);  // ⬅️ Crear ventana secundaria
    connect(selectorVentana, &SelectTeam::equipoSeleccionadoL, this, &MyForm::importarEquipoL);
    connect(selectorVentana, &SelectTeam::nombrarEquipoL, this, &MyForm::nombreEquipoL);
    selectorVentana->setAutoFillBackground(true);
    selectorVentana->show();
}

void MyForm::on_btnAddTeam_clickedV()
{
    char c='v';
    selectorVentana = new SelectTeam(nullptr,c,p);  // ⬅️ Crear ventana secundaria
    connect(selectorVentana, &SelectTeam::equipoSeleccionadoV, this, &MyForm::importarEquipoV);
    connect(selectorVentana, &SelectTeam::nombrarEquipoV, this, &MyForm::nombreEquipoV);
    selectorVentana->setAutoFillBackground(true);
    selectorVentana->show();
}

void MyForm::importarEquipoL(const QString &player)
{   
    ui->eLocal->addItem(player);
    int i=0;
    QString n;
    QString m;
    QString a;
    QString pos;
    while(i<player.size() and player[i]!='-'){
        n.push_back(player[i]);
        ++i;
    } i+=2; 
    n.chop(1);
    while(i<player.size() and player[i]!='-'){
        m.push_back(player[i]);
        ++i;
    } i+=2; 
    m.chop(1);
    while(i<player.size() and player[i]!='-'){
        a.push_back(player[i]);
        ++i;
    } i+=2; 
    a.chop(1);
    while(i<player.size()){
        pos.push_back(player[i]);
        ++i;
    }
    if (n=="") return;
    p.addLocal(n.toStdString(), m.toInt(), a.toStdString(), pos.toStdString());
    p.pintaLocal(pos,n);
}

void MyForm::importarEquipoV(const QString &player)
{   
    ui->eVisitante->addItem(player);
    int i=0;
    QString n;
    QString m;
    QString a;
    QString pos;
    while(i<player.size() and player[i]!='-'){
        n.push_back(player[i]);
        ++i;
    } i+=2; 
    n.chop(1);
    while(i<player.size() and player[i]!='-'){
        m.push_back(player[i]);
        ++i;
    } i+=2; 
    m.chop(1);
    while(i<player.size() and player[i]!='-'){
        a.push_back(player[i]);
        ++i;
    } i+=2; 
    a.chop(1);
    while(i<player.size()){
        pos.push_back(player[i]);
        ++i;
    }
    if (n=="") return;
    p.addVisitante(n.toStdString(), m.toInt(), a.toStdString(), pos.toStdString());
    p.pintaVisitante(pos,n);
}

void MyForm::nombreEquipoL(const QString &name){
    p.l.setname(name.toStdString());
}

void MyForm::nombreEquipoV(const QString &name){
    p.v.setname(name.toStdString());
}

void MyForm::togglePause() {
    if (!enPausa) {
        // Entrar en modo pausa
        pausaLoop = new QEventLoop(this);
        enPausa = true;
        pausaLoop->exec(); // Bloquea todo menos la interfaz
    } else {
        // Salir de la pausa
        enPausa = false;
        if (pausaLoop) {
            pausaLoop->quit();
            pausaLoop = nullptr;
        }
    }
}
