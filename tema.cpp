#include "tema.h"
#include "estilocompacto.h"

#include <QApplication>
#include <QFont>
#include <QPalette>
#include <QPushButton>
#include <QStyle>
#include <QSettings>
#include <QStyleFactory>

namespace Tema {

namespace {
bool g_oscuro = true;
bool g_leido = false;

struct Par { const char *oscuro; const char *claro; };
// Oscuro: paleta acordada. Claro: los colores que GRIFO usaba antes (verde de texto, rojo, etc.)
const Par kColores[] = {
    {"#111820", "#F2F4F3"},   // Fondo
    {"#1A2530", "#FFFFFF"},   // Panel
    {"#222F3A", "#FFFFFF"},   // Superficie
    {"#34434F", "#C9D1CC"},   // Borde
    {"#E6EDF2", "#1B5E20"},   // Texto
    {"#9BAAB5", "#6B7280"},   // TextoSec
    {"#36B8C4", "#0B6E99"},   // Acento
    {"#176A73", "#CFE8EE"},   // Seleccion
    {"#48B881", "#1A8F3A"},   // Ok
    {"#E9B44C", "#D98200"},   // Precaucion
    {"#E56B6F", "#C62828"},   // Error
    {"#6FA8DC", "#0B6E99"},   // Info
};
} // namespace

bool oscuro()
{
    if (!g_leido) {
        g_oscuro = QSettings().value("interfaz/tema", "oscuro").toString() != "claro";
        g_leido = true;
    }
    return g_oscuro;
}

void guardarOscuro(bool valor)
{
    QSettings().setValue("interfaz/tema", valor ? "oscuro" : "claro");
}

QString hex(Rol rol)
{
    return QString::fromLatin1(oscuro() ? kColores[rol].oscuro : kColores[rol].claro);
}

QColor color(Rol rol)
{
    return QColor(hex(rol));
}

QString span(Rol rol, const QString &texto, bool negrita)
{
    return QString("<span style='color:%1%2'>%3</span>").arg(hex(rol), negrita ? "; font-weight:bold" : "", texto);
}

void marcarPrimario(QPushButton *boton)
{
    if (!boton)
        return;
    boton->setProperty("primario", true);
    boton->style()->unpolish(boton);
    boton->style()->polish(boton);
}

void aplicar(QApplication &app)
{
    const bool compacta = QSettings().value("interfaz/compacta", true).toBool();

    if (!oscuro()) {
        // Claro: el aspecto nativo de siempre (macOS / Windows)
        if (compacta)
            QApplication::setStyle(new EstiloCompacto);
        return;
    }

    // Oscuro: estilo Fusion (respeta la paleta en todos los sistemas), compacto
    QStyle *base = QStyleFactory::create("Fusion");
    QApplication::setStyle(compacta ? new EstiloCompacto(base) : base);

    QPalette p;
    p.setColor(QPalette::Window, color(Fondo));
    p.setColor(QPalette::WindowText, color(Texto));
    p.setColor(QPalette::Base, color(Superficie));
    p.setColor(QPalette::AlternateBase, color(Panel));
    p.setColor(QPalette::Text, color(Texto));
    p.setColor(QPalette::PlaceholderText, color(TextoSec));
    p.setColor(QPalette::Button, color(Superficie));
    p.setColor(QPalette::ButtonText, color(Texto));
    p.setColor(QPalette::BrightText, Qt::white);
    p.setColor(QPalette::Highlight, color(Seleccion));
    p.setColor(QPalette::HighlightedText, Qt::white);
    p.setColor(QPalette::ToolTipBase, color(Superficie));
    p.setColor(QPalette::ToolTipText, color(Texto));
    p.setColor(QPalette::Link, color(Acento));
    p.setColor(QPalette::Mid, color(Borde));
    p.setColor(QPalette::Dark, QColor("#0B1016"));
    p.setColor(QPalette::Light, color(Borde));
    p.setColor(QPalette::Midlight, color(Borde));
    p.setColor(QPalette::Shadow, Qt::black);
    for (auto rol : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        p.setColor(QPalette::Disabled, rol, QColor("#5D6B76"));
    p.setColor(QPalette::Disabled, QPalette::Base, color(Panel));
    p.setColor(QPalette::Disabled, QPalette::Button, color(Panel));
    QApplication::setPalette(p);

    // Hoja de estilo global: paneles con el mismo fondo y bordes sutiles, foco y acción en cian
    QString qss = R"(
QToolTip { background: @SUP; color: @TXT; border: 1px solid @BOR; padding: 4px; }
QGroupBox { background: @PAN; border: 1px solid @BOR; border-radius: 8px; margin-top: 16px; padding: 4px 2px 2px 2px; }
QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; left: 10px; padding: 0 4px;
                   color: @TXT; font-weight: bold; }
QGroupBox::indicator { width: 14px; height: 14px; }
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit, QTextEdit {
    background: @SUP; border: 1px solid @BOR; border-radius: 5px; padding: 2px 6px;
    selection-background-color: @SEL; selection-color: white; }
QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus, QPlainTextEdit:focus, QTextEdit:focus {
    border: 1px solid @ACE; }
QLineEdit:disabled, QSpinBox:disabled, QDoubleSpinBox:disabled, QComboBox:disabled { background: @PAN; color: #5D6B76; }
QComboBox::drop-down { border: none; width: 18px; }
QComboBox QAbstractItemView { background: @SUP; border: 1px solid @BOR; selection-background-color: @SEL; outline: 0; }
QPushButton { background: @SUP; border: 1px solid @BOR; border-radius: 6px; padding: 5px 12px; min-height: 18px; }
QPushButton:hover { border-color: @ACE; }
QPushButton:pressed, QPushButton:checked { background: @SEL; border-color: @ACE; }
QPushButton:disabled { color: #5D6B76; background: @PAN; border-color: #2A3640; }
QPushButton[primario="true"] { background: @ACE; color: #0B1418; border: none; font-weight: bold; }
QPushButton[primario="true"]:hover { background: #4FCAD5; }
QPushButton[primario="true"]:disabled { background: #2C5458; color: #8AA3A8; }
QToolButton { background: transparent; border: none; border-radius: 6px; padding: 3px; }
QToolButton:hover { background: @SUP; }
QTabWidget::pane { border: none; border-top: 1px solid @BOR; top: -1px; }
QTabBar::tab { background: transparent; color: @TX2; padding: 6px 16px; border: none;
               border-bottom: 2px solid transparent; margin-right: 2px; }
QTabBar::tab:hover { color: @TXT; }
QTabBar::tab:selected { color: @TXT; border-bottom: 2px solid @ACE; }
QHeaderView::section { background: @PAN; color: @TX2; border: none; border-bottom: 1px solid @BOR;
                       border-right: 1px solid @BOR; padding: 3px 6px; }
QTableView, QTableWidget, QListView, QTreeView { background: @SUP; alternate-background-color: @PAN;
    gridline-color: @BOR; border: 1px solid @BOR; border-radius: 5px; selection-background-color: @SEL; }
QTableCornerButton::section { background: @PAN; border: none; }
QProgressBar { background: @SUP; border: 1px solid @BOR; border-radius: 4px; text-align: center; color: @TXT; }
QProgressBar::chunk { background: @ACE; border-radius: 3px; }
QScrollArea { background: transparent; border: none; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 0; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 0; }
QScrollBar::handle { background: @BOR; border-radius: 4px; min-height: 24px; min-width: 24px; }
QScrollBar::handle:hover { background: #4A5C69; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
QStatusBar { background: @FON; border-top: 1px solid @BOR; color: @TX2; }
QStatusBar::item { border: none; }
QMenuBar { background: @FON; color: @TXT; }
QMenuBar::item:selected { background: @SUP; }
QMenu { background: @SUP; border: 1px solid @BOR; }
QMenu::item:selected { background: @SEL; }
QSlider::groove:horizontal { height: 4px; background: @BOR; border-radius: 2px; }
QSlider::handle:horizontal { background: @ACE; width: 14px; margin: -6px 0; border-radius: 7px; }
QSplitter::handle { background: @BOR; }
)";
    qss.replace("@FON", hex(Fondo)).replace("@PAN", hex(Panel)).replace("@SUP", hex(Superficie))
        .replace("@BOR", hex(Borde)).replace("@TXT", hex(Texto)).replace("@TX2", hex(TextoSec))
        .replace("@ACE", hex(Acento)).replace("@SEL", hex(Seleccion));
    app.setStyleSheet(qss);
}

} // namespace Tema
