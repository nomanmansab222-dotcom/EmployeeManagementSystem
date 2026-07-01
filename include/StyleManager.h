#pragma once
#ifndef STYLEMANAGER_H
#define STYLEMANAGER_H

#include <QString>
#include <QColor>
#include <QPalette>

// StyleManager - centralises all UI styling (Static utility class)
class StyleManager {
public:
    // Color palette
    static const QString PRIMARY;
    static const QString PRIMARY_DARK;
    static const QString PRIMARY_LIGHT;
    static const QString ACCENT;
    static const QString SUCCESS;
    static const QString WARNING;
    static const QString DANGER;
    static const QString BACKGROUND;
    static const QString SURFACE;
    static const QString SURFACE_ALT;
    static const QString TEXT_PRIMARY;
    static const QString TEXT_SECONDARY;
    static const QString BORDER;

    // Full application stylesheet
    static QString getAppStyleSheet();

    // Component-level styles
    static QString getTableStyle();
    static QString getButtonPrimaryStyle();
    static QString getButtonDangerStyle();
    static QString getButtonSuccessStyle();
    static QString getButtonSecondaryStyle();
    static QString getSidebarStyle();
    static QString getCardStyle();
    static QString getInputStyle();
    static QString getHeaderStyle();
    static QString getStatCardStyle();
    static QString getBadgeStyle(const QString &color);

    // Role tag colors
    static QString getRoleColor(const QString &role);
    static QString getStatusColor(const QString &status);

    StyleManager() = delete;
};

#endif // STYLEMANAGER_H
