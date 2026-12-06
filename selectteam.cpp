#include "selectteam.h"
#include "ui_selectteam.h"

SelectTeam::SelectTeam(QWidget *parent, char c, partido &par)
    : QWidget(parent)
    , ui(new Ui::SelectTeam)
{
    ui->setupUi(this);
    t=c;
    p=par;
}

SelectTeam::~SelectTeam()
{
    delete ui;
}

void SelectTeam::on_btnImportTeam_clicked()
{
    QString equipo;
    QList<QListWidgetItem*> seleccionados = ui->listWidget->selectedItems();

    if (t=='l') {
            p.cleanL();
        for (QListWidgetItem *i : seleccionados){
            emit equipoSeleccionadoL(i->text()); 
         }
         for(QListWidgetItem *i : ui->equipos->selectedItems()) emit nombrarEquipoL(i->text());
    }
    else if (t=='v'){
            p.cleanV();
        for (QListWidgetItem *i : seleccionados){
            emit equipoSeleccionadoV(i->text()); 
         }
        for(QListWidgetItem *i : ui->equipos->selectedItems()) emit nombrarEquipoV(i->text());
    }
    close();  // Cerramos el widget si quieres
}

void SelectTeam::import(){
    QListWidgetItem *item=ui->equipos->currentItem();
    save();
    fileName = item->text();
    QString filePath = QCoreApplication::applicationDirPath() + "./equipos/" + fileName + ".txt";

    QFile file(filePath);

    // Crear el archivo si no existe
    if (!file.exists()) {
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            // Archivo vacío creado
            file.close();
        } else {
            QMessageBox::warning(this, "Error", "No se pudo crear el archivo.");
            return;
        }
    }

    // Ahora abrir para lectura
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "No se pudo abrir el archivo.");
        return;
    }

    ui->listWidget->clear();

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QListWidgetItem *item = new QListWidgetItem(line, ui->listWidget);
        item->setFlags(item->flags() | Qt::ItemIsEditable);  // Hacerlo editable
    }

    file.close();
}

void SelectTeam::save(){
    QString basePath = QCoreApplication::applicationDirPath();
    QString dirPath = basePath + "/equipos";

    QDir().mkpath(dirPath); // crea carpeta si no existe

    QString filePath = dirPath + "/" + fileName + ".txt";

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QString msg = "Error al abrir el archivo: " + file.errorString();
        QMessageBox::critical(this, "Fallo de escritura", msg);
        return;
    }

    QTextStream out(&file);

    for (int i = 0; i < ui->listWidget->count(); ++i) {
        QListWidgetItem *item = ui->listWidget->item(i);
        out << item->text() << "\n";
    }

    file.close();
}

void SelectTeam::rename(){

}