#pragma once
#include "ui_simulador.h"
#include "QtexteditStream.h"
#include "selectteam.h"
#include <QCloseEvent>
#include <QProcess>
using namespace std;

class MyForm : public QWidget
{
Q_OBJECT
public:
MyForm(QWidget *parent = 0);
~MyForm();
private:
    partido p;
    Ui::MyForm *ui;
    QTextEditStream* textEditStreamBuf;
    std::streambuf* oldCoutBuf;
    SelectTeam *selectorVentana;
    QGraphicsEllipseItem *pelota;
    QGraphicsScene *scene;
    int anchoCampo = 400;  // horizontal
    int altoCampo = 700;   // vertical
    QEventLoop *pausaLoop = nullptr;
    bool enPausa = false;
    public slots:
        void addLocal();
        void addVisitante();
        void restart();
        void start();
        void borrar();
        void crearcampo();
        void agregarJugador(const QString &nombre, int x, int y, QColor color);
        void writeTeams();
        void crearBalon(int x, int y);
        void nombreEquipoL(const QString &name);
        void nombreEquipoV(const QString &name);
        void pintaInicial();

        void togglePause();
        private slots:
        void cerrar();
        void on_btnAddTeam_clickedL();
        void on_btnAddTeam_clickedV();
        void importarEquipoL(const QString &player);
        void importarEquipoV(const QString &player);
    public:
        int trys=0;
    protected:
        void closeEvent(QCloseEvent *event) override;   
};