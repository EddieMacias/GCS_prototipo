/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>
#include "mapwidget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *label_2;
    MapWidget *mapa;
    QPushButton *btnZoomMas;
    QPushButton *btnArriba;
    QGroupBox *grpCoordenadas;
    QPushButton *btnAbajo;
    QPushButton *btnIzquierda;
    QPushButton *btnDerecha;
    QPushButton *btnZoomMenos;
    QLabel *label_3;
    QComboBox *cmbFuente;
    QMenuBar *menubar;
    QMenu *menuGRIFO;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 585);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(400, 0, 58, 16));
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(260, 20, 361, 20));
        mapa = new MapWidget(centralwidget);
        mapa->setObjectName("mapa");
        mapa->setGeometry(QRect(40, 90, 421, 391));
        btnZoomMas = new QPushButton(centralwidget);
        btnZoomMas->setObjectName("btnZoomMas");
        btnZoomMas->setGeometry(QRect(70, 60, 41, 32));
        btnArriba = new QPushButton(centralwidget);
        btnArriba->setObjectName("btnArriba");
        btnArriba->setGeometry(QRect(10, 90, 31, 32));
        grpCoordenadas = new QGroupBox(centralwidget);
        grpCoordenadas->setObjectName("grpCoordenadas");
        grpCoordenadas->setGeometry(QRect(480, 70, 251, 411));
        btnAbajo = new QPushButton(centralwidget);
        btnAbajo->setObjectName("btnAbajo");
        btnAbajo->setGeometry(QRect(10, 450, 31, 32));
        btnIzquierda = new QPushButton(centralwidget);
        btnIzquierda->setObjectName("btnIzquierda");
        btnIzquierda->setGeometry(QRect(40, 480, 31, 32));
        btnDerecha = new QPushButton(centralwidget);
        btnDerecha->setObjectName("btnDerecha");
        btnDerecha->setGeometry(QRect(430, 480, 31, 32));
        btnZoomMenos = new QPushButton(centralwidget);
        btnZoomMenos->setObjectName("btnZoomMenos");
        btnZoomMenos->setGeometry(QRect(30, 60, 41, 32));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(40, 40, 81, 20));
        label_3->setAlignment(Qt::AlignmentFlag::AlignCenter);
        cmbFuente = new QComboBox(centralwidget);
        cmbFuente->addItem(QString());
        cmbFuente->addItem(QString());
        cmbFuente->setObjectName("cmbFuente");
        cmbFuente->setGeometry(QRect(120, 60, 181, 32));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 30));
        menuGRIFO = new QMenu(menubar);
        menuGRIFO->setObjectName("menuGRIFO");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuGRIFO->menuAction());

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "GRIFO", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Gesti\303\263n Rob\303\263tica Integrada de Flotas Operativas tierra-aire.", nullptr));
        btnZoomMas->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        btnArriba->setText(QCoreApplication::translate("MainWindow", "\342\226\262", nullptr));
        grpCoordenadas->setTitle(QCoreApplication::translate("MainWindow", "Coordenadas	", nullptr));
        btnAbajo->setText(QCoreApplication::translate("MainWindow", "\342\226\274", nullptr));
        btnIzquierda->setText(QCoreApplication::translate("MainWindow", "\342\227\200", nullptr));
        btnDerecha->setText(QCoreApplication::translate("MainWindow", "\342\226\266", nullptr));
        btnZoomMenos->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "ZOOM", nullptr));
        cmbFuente->setItemText(0, QCoreApplication::translate("MainWindow", "Calles (OpenStreetMap)", nullptr));
        cmbFuente->setItemText(1, QCoreApplication::translate("MainWindow", "Satelite (ESRI)", nullptr));

        menuGRIFO->setTitle(QCoreApplication::translate("MainWindow", "GRIFO", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
