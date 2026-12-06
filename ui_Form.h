/********************************************************************************
** Form generated from reading UI file 'Form.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORM_H
#define UI_FORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MyForm
{
public:
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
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
    QPushButton *BotonAddLocal;
    QPushButton *BotonAddVisitante;
    QHBoxLayout *horizontalLayout_5;
    QVBoxLayout *verticalLayout_7;
    QLabel *label_5;
    QTextEdit *eLocal;
    QVBoxLayout *verticalLayout_5;
    QLabel *label_10;
    QTextEdit *eVisitante;
    QSpacerItem *horizontalSpacer_6;
    QVBoxLayout *verticalLayout_9;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_11;
    QPushButton *pushButton_4;
    QTextEdit *Out;
    QPushButton *pushButton;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *MyForm)
    {
        if (MyForm->objectName().isEmpty())
            MyForm->setObjectName("MyForm");
        MyForm->resize(984, 736);
        MyForm->setMinimumSize(QSize(281, 0));
        layoutWidget = new QWidget(MyForm);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(10, 20, 1037, 701));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        label = new QLabel(layoutWidget);
        label->setObjectName("label");

        verticalLayout_4->addWidget(label);

        nombre = new QLineEdit(layoutWidget);
        nombre->setObjectName("nombre");

        verticalLayout_4->addWidget(nombre);


        horizontalLayout->addLayout(verticalLayout_4);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_2 = new QLabel(layoutWidget);
        label_2->setObjectName("label_2");

        verticalLayout_3->addWidget(label_2);

        media = new QSpinBox(layoutWidget);
        media->setObjectName("media");
        media->setValue(60);

        verticalLayout_3->addWidget(media);


        horizontalLayout->addLayout(verticalLayout_3);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName("label_3");

        verticalLayout_2->addWidget(label_3);

        afinidad = new QComboBox(layoutWidget);
        afinidad->addItem(QString());
        afinidad->addItem(QString());
        afinidad->addItem(QString());
        afinidad->addItem(QString());
        afinidad->setObjectName("afinidad");

        verticalLayout_2->addWidget(afinidad);


        horizontalLayout->addLayout(verticalLayout_2);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName("label_4");

        verticalLayout->addWidget(label_4);

        BoxPos = new QComboBox(layoutWidget);
        BoxPos->addItem(QString());
        BoxPos->addItem(QString());
        BoxPos->addItem(QString());
        BoxPos->addItem(QString());
        BoxPos->setObjectName("BoxPos");

        verticalLayout->addWidget(BoxPos);


        horizontalLayout->addLayout(verticalLayout);

        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setObjectName("verticalLayout_8");
        BotonAddLocal = new QPushButton(layoutWidget);
        BotonAddLocal->setObjectName("BotonAddLocal");

        verticalLayout_8->addWidget(BotonAddLocal);

        BotonAddVisitante = new QPushButton(layoutWidget);
        BotonAddVisitante->setObjectName("BotonAddVisitante");

        verticalLayout_8->addWidget(BotonAddVisitante);


        horizontalLayout->addLayout(verticalLayout_8);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setObjectName("verticalLayout_7");
        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName("label_5");

        verticalLayout_7->addWidget(label_5);

        eLocal = new QTextEdit(layoutWidget);
        eLocal->setObjectName("eLocal");
        eLocal->setMinimumSize(QSize(250, 0));
        eLocal->setMaximumSize(QSize(250, 16777215));
        eLocal->setReadOnly(true);

        verticalLayout_7->addWidget(eLocal);


        horizontalLayout_5->addLayout(verticalLayout_7);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        label_10 = new QLabel(layoutWidget);
        label_10->setObjectName("label_10");

        verticalLayout_5->addWidget(label_10);

        eVisitante = new QTextEdit(layoutWidget);
        eVisitante->setObjectName("eVisitante");
        eVisitante->setMinimumSize(QSize(250, 0));
        eVisitante->setMaximumSize(QSize(250, 16777215));
        eVisitante->setReadOnly(true);

        verticalLayout_5->addWidget(eVisitante);


        horizontalLayout_5->addLayout(verticalLayout_5);

        horizontalSpacer_6 = new QSpacerItem(78, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        horizontalLayout_5->addItem(horizontalSpacer_6);

        verticalLayout_9 = new QVBoxLayout();
        verticalLayout_9->setObjectName("verticalLayout_9");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_11 = new QLabel(layoutWidget);
        label_11->setObjectName("label_11");

        horizontalLayout_4->addWidget(label_11);

        pushButton_4 = new QPushButton(layoutWidget);
        pushButton_4->setObjectName("pushButton_4");

        horizontalLayout_4->addWidget(pushButton_4);


        verticalLayout_9->addLayout(horizontalLayout_4);

        Out = new QTextEdit(layoutWidget);
        Out->setObjectName("Out");
        Out->setMinimumSize(QSize(350, 0));
        Out->setMaximumSize(QSize(350, 16777215));
        Out->setReadOnly(true);

        verticalLayout_9->addWidget(Out);


        horizontalLayout_5->addLayout(verticalLayout_9);


        gridLayout->addLayout(horizontalLayout_5, 1, 0, 1, 1);

        pushButton = new QPushButton(layoutWidget);
        pushButton->setObjectName("pushButton");

        gridLayout->addWidget(pushButton, 0, 1, 1, 1);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout->addItem(verticalSpacer, 1, 1, 1, 1);


        retranslateUi(MyForm);
        QObject::connect(BotonAddLocal, SIGNAL(clicked()), MyForm, SLOT(addLocal()));
        QObject::connect(BotonAddVisitante, SIGNAL(clicked()), MyForm, SLOT(addVisitante()));
        QObject::connect(pushButton, SIGNAL(clicked()), MyForm, SLOT(restart()));
        QObject::connect(pushButton, &QPushButton::clicked, Out, qOverload<>(&QTextEdit::clear));
        QObject::connect(pushButton, &QPushButton::clicked, eVisitante, qOverload<>(&QTextEdit::clear));
        QObject::connect(pushButton, &QPushButton::clicked, eLocal, qOverload<>(&QTextEdit::clear));
        QObject::connect(pushButton, &QPushButton::clicked, nombre, qOverload<>(&QLineEdit::clear));
        QObject::connect(pushButton_4, SIGNAL(clicked()), MyForm, SLOT(start()));

        QMetaObject::connectSlotsByName(MyForm);
    } // setupUi

    void retranslateUi(QWidget *MyForm)
    {
        MyForm->setWindowTitle(QCoreApplication::translate("MyForm", "Form", nullptr));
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

        BotonAddLocal->setText(QCoreApplication::translate("MyForm", "a\303\261adir local", nullptr));
        BotonAddVisitante->setText(QCoreApplication::translate("MyForm", "a\303\261adir visitante", nullptr));
        label_5->setText(QCoreApplication::translate("MyForm", "Local", nullptr));
        eLocal->setHtml(QCoreApplication::translate("MyForm", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'MS Shell Dlg 2'; font-size:8.25pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        label_10->setText(QCoreApplication::translate("MyForm", "visitante", nullptr));
        eVisitante->setHtml(QCoreApplication::translate("MyForm", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'MS Shell Dlg 2'; font-size:8.25pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p></body></html>", nullptr));
        label_11->setText(QCoreApplication::translate("MyForm", "partido", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MyForm", "generar", nullptr));
        pushButton->setText(QCoreApplication::translate("MyForm", "Restart", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MyForm: public Ui_MyForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORM_H
