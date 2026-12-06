/********************************************************************************
** Form generated from reading UI file 'simulador.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SIMULADOR_H
#define UI_SIMULADOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MyForm
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_7;
    QVBoxLayout *verticalLayout_12;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout_4;
    QLabel *label;
    QLineEdit *nombre;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_2;
    QSpinBox *media;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_3;
    QComboBox *afinidad;
    QVBoxLayout *verticalLayout;
    QLabel *label_4;
    QComboBox *BoxPos;
    QVBoxLayout *verticalLayout_8;
    QHBoxLayout *horizontalLayout_5;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_5;
    QPushButton *BotonAddLocal;
    QListWidget *eLocal;
    QPushButton *importLocal;
    QVBoxLayout *verticalLayout_6;
    QPushButton *pushButton_2;
    QSpacerItem *verticalSpacer_2;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_10;
    QPushButton *BotonAddVisitante;
    QListWidget *eVisitante;
    QPushButton *importVisitante;
    QSpacerItem *horizontalSpacer_6;
    QVBoxLayout *verticalLayout_9;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_11;
    QPushButton *generar;
    QTextEdit *Out;
    QVBoxLayout *verticalLayout_11;
    QHBoxLayout *horizontalLayout_6;
    QVBoxLayout *verticalLayout_10;
    QPushButton *pushButton;
    QPushButton *pause;
    QSpacerItem *horizontalSpacer;
    QLineEdit *seed;
    QRadioButton *animaciones;
    QGraphicsView *game;

    void setupUi(QWidget *MyForm)
    {
        if (MyForm->objectName().isEmpty())
            MyForm->setObjectName("MyForm");
        MyForm->resize(1455, 798);
        MyForm->setMinimumSize(QSize(1057, 711));
        MyForm->setAutoFillBackground(false);
        MyForm->setStyleSheet(QString::fromUtf8("background-color: rgb(234, 233, 233);\n"
""));
        gridLayout = new QGridLayout(MyForm);
        gridLayout->setObjectName("gridLayout");
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        verticalLayout_12 = new QVBoxLayout();
        verticalLayout_12->setObjectName("verticalLayout_12");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        label = new QLabel(MyForm);
        label->setObjectName("label");

        verticalLayout_4->addWidget(label);

        nombre = new QLineEdit(MyForm);
        nombre->setObjectName("nombre");

        verticalLayout_4->addWidget(nombre);


        horizontalLayout->addLayout(verticalLayout_4);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_2 = new QLabel(MyForm);
        label_2->setObjectName("label_2");

        verticalLayout_3->addWidget(label_2);

        media = new QSpinBox(MyForm);
        media->setObjectName("media");
        media->setValue(60);

        verticalLayout_3->addWidget(media);


        horizontalLayout->addLayout(verticalLayout_3);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        label_3 = new QLabel(MyForm);
        label_3->setObjectName("label_3");

        verticalLayout_2->addWidget(label_3);

        afinidad = new QComboBox(MyForm);
        afinidad->addItem(QString());
        afinidad->addItem(QString());
        afinidad->addItem(QString());
        afinidad->addItem(QString());
        afinidad->setObjectName("afinidad");

        verticalLayout_2->addWidget(afinidad);


        horizontalLayout->addLayout(verticalLayout_2);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        label_4 = new QLabel(MyForm);
        label_4->setObjectName("label_4");

        verticalLayout->addWidget(label_4);

        BoxPos = new QComboBox(MyForm);
        BoxPos->addItem(QString());
        BoxPos->addItem(QString());
        BoxPos->addItem(QString());
        BoxPos->addItem(QString());
        BoxPos->setObjectName("BoxPos");

        verticalLayout->addWidget(BoxPos);


        horizontalLayout->addLayout(verticalLayout);

        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setObjectName("verticalLayout_8");

        horizontalLayout->addLayout(verticalLayout_8);


        verticalLayout_12->addLayout(horizontalLayout);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setObjectName("verticalLayout_7");
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_5 = new QLabel(MyForm);
        label_5->setObjectName("label_5");

        horizontalLayout_2->addWidget(label_5);

        BotonAddLocal = new QPushButton(MyForm);
        BotonAddLocal->setObjectName("BotonAddLocal");

        horizontalLayout_2->addWidget(BotonAddLocal);


        verticalLayout_7->addLayout(horizontalLayout_2);

        eLocal = new QListWidget(MyForm);
        eLocal->setObjectName("eLocal");
        eLocal->setMaximumSize(QSize(275, 635));

        verticalLayout_7->addWidget(eLocal);

        importLocal = new QPushButton(MyForm);
        importLocal->setObjectName("importLocal");

        verticalLayout_7->addWidget(importLocal);


        horizontalLayout_5->addLayout(verticalLayout_7);

        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName("verticalLayout_6");
        pushButton_2 = new QPushButton(MyForm);
        pushButton_2->setObjectName("pushButton_2");

        verticalLayout_6->addWidget(pushButton_2);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_6->addItem(verticalSpacer_2);


        horizontalLayout_5->addLayout(verticalLayout_6);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_10 = new QLabel(MyForm);
        label_10->setObjectName("label_10");

        horizontalLayout_3->addWidget(label_10);

        BotonAddVisitante = new QPushButton(MyForm);
        BotonAddVisitante->setObjectName("BotonAddVisitante");

        horizontalLayout_3->addWidget(BotonAddVisitante);


        verticalLayout_5->addLayout(horizontalLayout_3);

        eVisitante = new QListWidget(MyForm);
        eVisitante->setObjectName("eVisitante");
        eVisitante->setMaximumSize(QSize(275, 635));

        verticalLayout_5->addWidget(eVisitante);

        importVisitante = new QPushButton(MyForm);
        importVisitante->setObjectName("importVisitante");

        verticalLayout_5->addWidget(importVisitante);


        horizontalLayout_5->addLayout(verticalLayout_5);

        horizontalSpacer_6 = new QSpacerItem(78, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        horizontalLayout_5->addItem(horizontalSpacer_6);

        verticalLayout_9 = new QVBoxLayout();
        verticalLayout_9->setObjectName("verticalLayout_9");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_11 = new QLabel(MyForm);
        label_11->setObjectName("label_11");

        horizontalLayout_4->addWidget(label_11);

        generar = new QPushButton(MyForm);
        generar->setObjectName("generar");

        horizontalLayout_4->addWidget(generar);


        verticalLayout_9->addLayout(horizontalLayout_4);

        Out = new QTextEdit(MyForm);
        Out->setObjectName("Out");
        Out->setMinimumSize(QSize(350, 0));
        Out->setMaximumSize(QSize(350, 16777215));
        Out->setReadOnly(true);

        verticalLayout_9->addWidget(Out);


        horizontalLayout_5->addLayout(verticalLayout_9);


        verticalLayout_12->addLayout(horizontalLayout_5);


        horizontalLayout_7->addLayout(verticalLayout_12);

        verticalLayout_11 = new QVBoxLayout();
        verticalLayout_11->setObjectName("verticalLayout_11");
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        verticalLayout_10 = new QVBoxLayout();
        verticalLayout_10->setObjectName("verticalLayout_10");
        pushButton = new QPushButton(MyForm);
        pushButton->setObjectName("pushButton");

        verticalLayout_10->addWidget(pushButton);

        pause = new QPushButton(MyForm);
        pause->setObjectName("pause");

        verticalLayout_10->addWidget(pause);


        horizontalLayout_6->addLayout(verticalLayout_10);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer);

        seed = new QLineEdit(MyForm);
        seed->setObjectName("seed");

        horizontalLayout_6->addWidget(seed);

        animaciones = new QRadioButton(MyForm);
        animaciones->setObjectName("animaciones");
        animaciones->setChecked(true);

        horizontalLayout_6->addWidget(animaciones);


        verticalLayout_11->addLayout(horizontalLayout_6);

        game = new QGraphicsView(MyForm);
        game->setObjectName("game");
        game->setMinimumSize(QSize(410, 710));

        verticalLayout_11->addWidget(game);


        horizontalLayout_7->addLayout(verticalLayout_11);


        gridLayout->addLayout(horizontalLayout_7, 0, 0, 1, 1);


        retranslateUi(MyForm);
        QObject::connect(pushButton, SIGNAL(clicked()), MyForm, SLOT(restart()));
        QObject::connect(BotonAddLocal, SIGNAL(clicked()), MyForm, SLOT(addLocal()));
        QObject::connect(eLocal, &QListWidget::clicked, eVisitante, qOverload<>(&QListWidget::clearSelection));
        QObject::connect(pushButton_2, SIGNAL(clicked()), MyForm, SLOT(borrar()));
        QObject::connect(pushButton, &QPushButton::clicked, eVisitante, qOverload<>(&QListWidget::clear));
        QObject::connect(eVisitante, &QListWidget::clicked, eLocal, qOverload<>(&QListWidget::clearSelection));
        QObject::connect(pushButton, &QPushButton::clicked, Out, qOverload<>(&QTextEdit::clear));
        QObject::connect(pushButton, &QPushButton::clicked, eLocal, qOverload<>(&QListWidget::clear));
        QObject::connect(pushButton, &QPushButton::clicked, nombre, qOverload<>(&QLineEdit::clear));
        QObject::connect(BotonAddVisitante, SIGNAL(clicked()), MyForm, SLOT(addVisitante()));

        QMetaObject::connectSlotsByName(MyForm);
    } // setupUi

    void retranslateUi(QWidget *MyForm)
    {
        MyForm->setWindowTitle(QCoreApplication::translate("MyForm", "simulador", nullptr));
        label->setText(QCoreApplication::translate("MyForm", "nombre", nullptr));
        nombre->setText(QString());
        label_2->setText(QCoreApplication::translate("MyForm", "media", nullptr));
        label_3->setText(QCoreApplication::translate("MyForm", "afinidad", nullptr));
        afinidad->setItemText(0, QCoreApplication::translate("MyForm", "fuego", nullptr));
        afinidad->setItemText(1, QCoreApplication::translate("MyForm", "aire", nullptr));
        afinidad->setItemText(2, QCoreApplication::translate("MyForm", "bosque", nullptr));
        afinidad->setItemText(3, QCoreApplication::translate("MyForm", "monta\303\261a", nullptr));

        label_4->setText(QCoreApplication::translate("MyForm", "posici\303\263n", nullptr));
        BoxPos->setItemText(0, QCoreApplication::translate("MyForm", "delantero", nullptr));
        BoxPos->setItemText(1, QCoreApplication::translate("MyForm", "mediocentro", nullptr));
        BoxPos->setItemText(2, QCoreApplication::translate("MyForm", "defensa", nullptr));
        BoxPos->setItemText(3, QCoreApplication::translate("MyForm", "portero", nullptr));

        label_5->setText(QCoreApplication::translate("MyForm", "Local", nullptr));
        BotonAddLocal->setText(QCoreApplication::translate("MyForm", "a\303\261adir local", nullptr));
        importLocal->setText(QCoreApplication::translate("MyForm", "a\303\261adir equipo", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MyForm", "quitar", nullptr));
        label_10->setText(QCoreApplication::translate("MyForm", "visitante", nullptr));
        BotonAddVisitante->setText(QCoreApplication::translate("MyForm", "a\303\261adir visitante", nullptr));
        importVisitante->setText(QCoreApplication::translate("MyForm", "a\303\261adir equipo", nullptr));
        label_11->setText(QCoreApplication::translate("MyForm", "partido", nullptr));
        generar->setText(QCoreApplication::translate("MyForm", "generar", nullptr));
        pushButton->setText(QCoreApplication::translate("MyForm", "Restart", nullptr));
        pause->setText(QCoreApplication::translate("MyForm", "Pausa / Reanudar", nullptr));
        seed->setText(QString());
        seed->setPlaceholderText(QCoreApplication::translate("MyForm", "seed", nullptr));
        animaciones->setText(QCoreApplication::translate("MyForm", "animaciones", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MyForm: public Ui_MyForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SIMULADOR_H
