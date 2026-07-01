#pragma once
#ifndef UTILITIES_H
#define UTILITIES_H

#include <QString>
#include <QColor>
#include <QDate>
#include <QStringList>

// Utility class with static methods - Static Polymorphism (function overloading)
class Utilities {
public:
    // Static Polymorphism - overloaded format functions
    static QString formatCurrency(double value);
    static QString formatCurrency(int value);
    static QString formatCurrency(long long value);

    static QString formatDate(const QDate &date);
    static QString formatDate(const QString &dateStr);
    static QString formatDate(int year, int month, int day);

    static QString truncate(const QString &text, int maxLen = 30);
    static QString truncate(const QString &text, int maxLen, const QString &suffix);

    // Color utilities for UI
    static QColor roleColor(const QString &role);
    static QColor statusColor(const QString &status);
    static QColor departmentColor(const QString &dept);

    // Validation utilities
    static bool isValidEmail(const QString &email);
    static bool isValidPhone(const QString &phone);
    static bool isValidSalary(double salary);
    static bool isValidName(const QString &name);

    // String utilities
    static QStringList splitCsv(const QString &csv);
    static QString joinList(const QStringList &list, const QString &sep = ", ");
    static QString capitalize(const QString &str);

    // Math utilities
    static double roundToTwo(double value);
    static double percentageDiff(double oldVal, double newVal);

    Utilities() = delete; // Non-instantiable utility class
};

#endif // UTILITIES_H
