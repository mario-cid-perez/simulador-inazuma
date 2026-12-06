#ifndef SELECTTEAM_H
#define SELECTTEAM_H

#include <QWidget>
#include <QFile>         
#include <QTextStream>
#include <QListWidget>       
#include <QListWidgetItem>   
#include <QDir>
#include <QMessageBox>
#include "partido.hh"

namespace Ui {
class SelectTeam;
}

class SelectTeam : public QWidget
{
    Q_OBJECT

public:
    explicit SelectTeam(QWidget *parent, char c, partido &p);
    ~SelectTeam();

signals:
    void equipoSeleccionadoL(const QString &equipo);  // 👈 Señal para comunicar al padre
    void equipoSeleccionadoV(const QString &equipo);
    void nombrarEquipoV(const QString &n);
    void nombrarEquipoL(const QString &n);
private slots:
    void on_btnImportTeam_clicked();
    void import();
    void save();
    void rename();
private:
    Ui::SelectTeam *ui;
    char t;
    partido p;
    QString fileName;
};

#endif // SELECTTEAM_H