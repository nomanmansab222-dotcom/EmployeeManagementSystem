#include "StyleManager.h"

// Color palette
const QString StyleManager::PRIMARY       = "#4f46e5";
const QString StyleManager::PRIMARY_DARK  = "#3730a3";
const QString StyleManager::PRIMARY_LIGHT = "#818cf8";
const QString StyleManager::ACCENT        = "#06b6d4";
const QString StyleManager::SUCCESS       = "#10b981";
const QString StyleManager::WARNING       = "#f59e0b";
const QString StyleManager::DANGER        = "#ef4444";
const QString StyleManager::BACKGROUND    = "#0f172a";
const QString StyleManager::SURFACE       = "#1e293b";
const QString StyleManager::SURFACE_ALT   = "#334155";
const QString StyleManager::TEXT_PRIMARY  = "#f1f5f9";
const QString StyleManager::TEXT_SECONDARY= "#94a3b8";
const QString StyleManager::BORDER        = "#334155";

QString StyleManager::getAppStyleSheet()
{
    return QString(R"(
QMainWindow {
    background-color: %1;
    color: %2;
}
QWidget {
    background-color: %1;
    color: %2;
    font-family: "Segoe UI", "Arial", sans-serif;
    font-size: 13px;
}
QScrollArea, QScrollArea > QWidget > QWidget {
    background-color: %1;
    border: none;
}
QScrollBar:vertical {
    background: %3;
    width: 8px;
    border-radius: 4px;
}
QScrollBar::handle:vertical {
    background: %4;
    border-radius: 4px;
    min-height: 20px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
QScrollBar:horizontal {
    background: %3;
    height: 8px;
    border-radius: 4px;
}
QScrollBar::handle:horizontal {
    background: %4;
    border-radius: 4px;
}
QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }
QToolTip {
    background-color: %3;
    color: %2;
    border: 1px solid %4;
    border-radius: 6px;
    padding: 4px 8px;
    font-size: 12px;
}
QMenuBar {
    background-color: %3;
    color: %2;
    border-bottom: 1px solid %4;
    padding: 4px;
}
QMenuBar::item {
    padding: 6px 12px;
    border-radius: 6px;
}
QMenuBar::item:selected { background-color: %4; }
QMenu {
    background-color: %3;
    color: %2;
    border: 1px solid %4;
    border-radius: 8px;
    padding: 4px;
}
QMenu::item { padding: 8px 20px; border-radius: 6px; }
QMenu::item:selected { background-color: %5; color: white; }
QMenu::separator { height: 1px; background: %4; margin: 4px 12px; }
QStatusBar {
    background-color: %3;
    color: %6;
    border-top: 1px solid %4;
    padding: 2px 8px;
}
QSplitter::handle { background-color: %4; width: 1px; }
QDialog {
    background-color: %3;
    border: 1px solid %4;
    border-radius: 12px;
}
QGroupBox {
    color: %6;
    border: 1px solid %4;
    border-radius: 8px;
    margin-top: 16px;
    padding: 12px;
    font-weight: 600;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 12px;
    padding: 0 6px;
    color: %7;
    font-size: 12px;
    text-transform: uppercase;
    letter-spacing: 0.5px;
}
QMessageBox {
    background-color: %3;
    color: %2;
}
QMessageBox QPushButton {
    min-width: 80px;
    padding: 8px 16px;
}
)").arg(BACKGROUND, TEXT_PRIMARY, SURFACE, SURFACE_ALT,
        PRIMARY, TEXT_SECONDARY, PRIMARY_LIGHT);
}

QString StyleManager::getTableStyle()
{
    return QString(R"(
QTableView {
    background-color: %1;
    alternate-background-color: %2;
    color: %3;
    border: 1px solid %4;
    border-radius: 10px;
    gridline-color: %4;
    selection-background-color: %5;
    selection-color: white;
    outline: none;
    font-size: 13px;
}
QTableView::item {
    padding: 10px 14px;
    border: none;
}
QTableView::item:selected {
    background-color: %5;
    color: white;
}
QTableView::item:hover:!selected {
    background-color: %6;
}
QHeaderView::section {
    background-color: %2;
    color: %7;
    padding: 12px 14px;
    border: none;
    border-bottom: 2px solid %5;
    font-weight: 700;
    font-size: 11px;
    text-transform: uppercase;
    letter-spacing: 0.8px;
}
QHeaderView::section:hover {
    background-color: %4;
    color: %8;
}
QHeaderView::section:first { border-radius: 0; }
QTableCornerButton::section {
    background-color: %2;
    border: none;
    border-bottom: 2px solid %5;
}
)").arg(SURFACE, BACKGROUND, TEXT_PRIMARY, SURFACE_ALT,
        PRIMARY, SURFACE_ALT, TEXT_SECONDARY, TEXT_PRIMARY);
}

QString StyleManager::getButtonPrimaryStyle()
{
    return QString(R"(
QPushButton {
    background-color: %1;
    color: white;
    border: none;
    border-radius: 8px;
    padding: 10px 20px;
    font-weight: 600;
    font-size: 13px;
}
QPushButton:hover { background-color: %2; }
QPushButton:pressed { background-color: %3; }
QPushButton:disabled { background-color: %4; color: %5; }
)").arg(PRIMARY, "#6366f1", PRIMARY_DARK, SURFACE_ALT, TEXT_SECONDARY);
}

QString StyleManager::getButtonDangerStyle()
{
    return QString(R"(
QPushButton {
    background-color: %1;
    color: white;
    border: none;
    border-radius: 8px;
    padding: 10px 20px;
    font-weight: 600;
    font-size: 13px;
}
QPushButton:hover { background-color: #dc2626; }
QPushButton:pressed { background-color: #b91c1c; }
QPushButton:disabled { background-color: %2; color: %3; }
)").arg(DANGER, SURFACE_ALT, TEXT_SECONDARY);
}

QString StyleManager::getButtonSuccessStyle()
{
    return QString(R"(
QPushButton {
    background-color: %1;
    color: white;
    border: none;
    border-radius: 8px;
    padding: 10px 20px;
    font-weight: 600;
    font-size: 13px;
}
QPushButton:hover { background-color: #059669; }
QPushButton:pressed { background-color: #047857; }
)").arg(SUCCESS);
}

QString StyleManager::getButtonSecondaryStyle()
{
    return QString(R"(
QPushButton {
    background-color: transparent;
    color: %1;
    border: 1px solid %2;
    border-radius: 8px;
    padding: 10px 20px;
    font-weight: 600;
    font-size: 13px;
}
QPushButton:hover { background-color: %3; border-color: %4; color: %5; }
QPushButton:pressed { background-color: %3; }
)").arg(TEXT_SECONDARY, SURFACE_ALT, SURFACE_ALT, TEXT_PRIMARY, TEXT_PRIMARY);
}

QString StyleManager::getSidebarStyle()
{
    return QString(R"(
QWidget#sidebar {
    background-color: %1;
    border-right: 1px solid %2;
}
QPushButton#navBtn {
    background-color: transparent;
    color: %3;
    border: none;
    border-radius: 8px;
    padding: 12px 16px;
    font-size: 13px;
    font-weight: 500;
    text-align: left;
}
QPushButton#navBtn:hover { background-color: %4; color: %5; }
QPushButton#navBtn:checked {
    background-color: %6;
    color: white;
    font-weight: 700;
}
)").arg(SURFACE, BORDER, TEXT_SECONDARY, SURFACE_ALT, TEXT_PRIMARY, PRIMARY);
}

QString StyleManager::getCardStyle()
{
    return QString(R"(
QFrame#card {
    background-color: %1;
    border: 1px solid %2;
    border-radius: 12px;
    padding: 16px;
}
)").arg(SURFACE, BORDER);
}

QString StyleManager::getInputStyle()
{
    return QString(R"(
QLineEdit, QDoubleSpinBox, QSpinBox, QDateEdit, QComboBox {
    background-color: %1;
    color: %2;
    border: 1px solid %3;
    border-radius: 8px;
    padding: 10px 14px;
    font-size: 13px;
    selection-background-color: %4;
}
QLineEdit:focus, QDoubleSpinBox:focus, QSpinBox:focus,
QDateEdit:focus, QComboBox:focus {
    border: 2px solid %4;
    padding: 9px 13px;
}
QLineEdit:hover, QDoubleSpinBox:hover, QSpinBox:hover,
QDateEdit:hover, QComboBox:hover { border-color: %5; }
QComboBox::drop-down {
    border: none;
    width: 28px;
}
QComboBox::down-arrow {
    image: none;
    border-left: 5px solid transparent;
    border-right: 5px solid transparent;
    border-top: 6px solid %5;
    margin-right: 8px;
}
QComboBox QAbstractItemView {
    background-color: %6;
    color: %2;
    border: 1px solid %3;
    border-radius: 8px;
    selection-background-color: %4;
    outline: none;
}
QComboBox QAbstractItemView::item { padding: 8px 14px; }
QSpinBox::up-button, QSpinBox::down-button,
QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {
    border: none;
    background: %3;
    border-radius: 4px;
    width: 18px;
}
QDateEdit::drop-down { border: none; width: 28px; }
QCheckBox { color: %2; font-size: 13px; }
QCheckBox::indicator {
    width: 18px; height: 18px;
    border: 2px solid %3;
    border-radius: 4px;
    background: %1;
}
QCheckBox::indicator:checked {
    background-color: %4;
    border-color: %4;
}
)").arg(SURFACE, TEXT_PRIMARY, SURFACE_ALT, PRIMARY,
        TEXT_SECONDARY, BACKGROUND);
}

QString StyleManager::getStatCardStyle()
{
    return QString(R"(
QFrame#statCard {
    background-color: %1;
    border: 1px solid %2;
    border-radius: 12px;
}
)").arg(SURFACE, BORDER);
}

QString StyleManager::getBadgeStyle(const QString &color)
{
    return QString(R"(
QLabel {
    background-color: %1;
    color: white;
    border-radius: 4px;
    padding: 2px 8px;
    font-size: 11px;
    font-weight: 700;
})").arg(color);
}

QString StyleManager::getRoleColor(const QString &role)
{
    if (role == "Manager")   return "#6366f1";
    if (role == "Developer") return "#10b981";
    if (role == "Designer")  return "#f59e0b";
    if (role == "Analyst")   return "#3b82f6";
    return "#64748b";
}

QString StyleManager::getStatusColor(const QString &status)
{
    if (status == "Active")     return "#10b981";
    if (status == "On Leave")   return "#f59e0b";
    if (status == "Terminated") return "#ef4444";
    return "#64748b";
}
