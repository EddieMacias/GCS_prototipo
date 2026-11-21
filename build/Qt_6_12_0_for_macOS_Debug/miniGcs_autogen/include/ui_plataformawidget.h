/********************************************************************************
** Form generated from reading UI file 'plataformawidget.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLATAFORMAWIDGET_H
#define UI_PLATAFORMAWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PlataformaWidget
{
public:
    QLabel *label;

    void setupUi(QWidget *PlataformaWidget)
    {
        if (PlataformaWidget->objectName().isEmpty())
            PlataformaWidget->setObjectName("PlataformaWidget");
        PlataformaWidget->resize(754, 486);
        label = new QLabel(PlataformaWidget);
        label->setObjectName("label");
        label->setGeometry(QRect(190, 80, 58, 16));

        retranslateUi(PlataformaWidget);

        QMetaObject::connectSlotsByName(PlataformaWidget);
    } // setupUi

    void retranslateUi(QWidget *PlataformaWidget)
    {
        PlataformaWidget->setWindowTitle(QCoreApplication::translate("PlataformaWidget", "Form", nullptr));
        label->setText(QCoreApplication::translate("PlataformaWidget", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PlataformaWidget: public Ui_PlataformaWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLATAFORMAWIDGET_H
