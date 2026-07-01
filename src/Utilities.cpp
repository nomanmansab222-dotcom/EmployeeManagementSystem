#include "Utilities.h"
#include <QLocale>
#include <QRegularExpression>
#include <QtMath>

// Static Polymorphism - overloaded formatCurrency
QString Utilities::formatCurrency(double value)
{
    return QString("$%1").arg(QLocale(QLocale::English).toString(value, 'f', 2));
}

QString Utilities::formatCurrency(int value)
{
    return QString("$%1").arg(QLocale(QLocale::English).toString(value));
}

QString Utilities::formatCurrency(long long value)
{
    return QString("$%1").arg(QLocale(QLocale::English).toString((qlonglong)value));
}

// Static Polymorphism - overloaded formatDate
QString Utilities::formatDate(const QDate &date)
{
    return date.toString("MMM dd, yyyy");
}

QString Utilities::formatDate(const QString &dateStr)
{
    QDate d = QDate::fromString(dateStr, Qt::ISODate);
    return d.isValid() ? d.toString("MMM dd, yyyy") : dateStr;
}

QString Utilities::formatDate(int year, int month, int day)
{
    return QDate(year, month, day).toString("MMM dd, yyyy");
}

// Static Polymorphism - overloaded truncate
QString Utilities::truncate(const QString &text, int maxLen)
{
    return truncate(text, maxLen, "…");
}

QString Utilities::truncate(const QString &text, int maxLen, const QString &suffix)
{
    if (text.length() <= maxLen) return text;
    return text.left(maxLen - suffix.length()) + suffix;
}

// Color utilities
QColor Utilities::roleColor(const QString &role)
{
    if (role == "Manager")   return QColor("#6366f1");
    if (role == "Developer") return QColor("#10b981");
    if (role == "Designer")  return QColor("#f59e0b");
    if (role == "Analyst")   return QColor("#3b82f6");
    return QColor("#64748b");
}

QColor Utilities::statusColor(const QString &status)
{
    if (status == "Active")     return QColor("#10b981");
    if (status == "On Leave")   return QColor("#f59e0b");
    if (status == "Terminated") return QColor("#ef4444");
    return QColor("#64748b");
}

QColor Utilities::departmentColor(const QString &dept)
{
    if (dept == "Engineering") return QColor("#3b82f6");
    if (dept == "Management")  return QColor("#6366f1");
    if (dept == "Design")      return QColor("#f59e0b");
    if (dept == "Analytics")   return QColor("#10b981");
    if (dept == "HR")          return QColor("#ec4899");
    if (dept == "Finance")     return QColor("#14b8a6");
    return QColor("#64748b");
}

// Validation
bool Utilities::isValidEmail(const QString &email)
{
    QRegularExpression re(R"(^[a-zA-Z0-9._%+\-]+@[a-zA-Z0-9.\-]+\.[a-zA-Z]{2,}$)");
    return re.match(email).hasMatch();
}

bool Utilities::isValidPhone(const QString &phone)
{
    QRegularExpression re(R"(^\+?[\d\s\-\(\)]{7,15}$)");
    return re.match(phone).hasMatch();
}

bool Utilities::isValidSalary(double salary)
{
    return salary >= 1000.0 && salary <= 10000000.0;
}

bool Utilities::isValidName(const QString &name)
{
    return !name.trimmed().isEmpty() && name.trimmed().length() >= 2;
}

// String utilities
QStringList Utilities::splitCsv(const QString &csv)
{
    QStringList result;
    for (const auto &s : csv.split(','))
        if (!s.trimmed().isEmpty())
            result.append(s.trimmed());
    return result;
}

QString Utilities::joinList(const QStringList &list, const QString &sep)
{
    return list.join(sep);
}

QString Utilities::capitalize(const QString &str)
{
    if (str.isEmpty()) return str;
    return str[0].toUpper() + str.mid(1).toLower();
}

// Math utilities
double Utilities::roundToTwo(double value)
{
    return qRound(value * 100.0) / 100.0;
}

double Utilities::percentageDiff(double oldVal, double newVal)
{
    if (qFuzzyIsNull(oldVal)) return 0.0;
    return ((newVal - oldVal) / oldVal) * 100.0;
}
