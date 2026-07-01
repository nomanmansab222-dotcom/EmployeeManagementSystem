#include "FileHandler.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTextStream>
#include <QDateTime>
#include <QDir>
#include <QCoreApplication>

const QString FileHandler::DEFAULT_FILE = "employees.json";

FileHandler::FileHandler(const QString &filePath)
    : m_filePath(filePath.isEmpty() ? getDefaultFilePath() : filePath)
{}

bool FileHandler::saveToJson(const QVector<Employee*> &employees) const
{
    QJsonArray arr;
    for (auto *emp : employees)
        arr.append(emp->toJson());

    QJsonObject root;
    root["employees"]    = arr;
    root["savedAt"]      = QDateTime::currentDateTime().toString(Qt::ISODate);
    root["totalCount"]   = arr.size();

    QJsonDocument doc(root);
    QFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

QJsonArray FileHandler::loadFromJson() const
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return QJsonArray();

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject())
        return QJsonArray();

    return doc.object()["employees"].toArray();
}

bool FileHandler::exportToCsv(const QVector<Employee*> &employees,
                               const QString &csvPath) const
{
    QFile file(csvPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    // Header
    out << "ID,Name,Role,Department,Email,Phone,Base Salary,"
           "Bonus,Total Compensation,Status,Joining Date,Years of Service\n";

    for (auto *emp : employees) {
        out << emp->getId() << ","
            << "\"" << emp->getName() << "\","
            << emp->getRole() << ","
            << Employee::departmentToString(emp->getDepartment()) << ","
            << emp->getEmail() << ","
            << emp->getPhone() << ","
            << QString::number(emp->getBaseSalary(), 'f', 2) << ","
            << QString::number(emp->calculateBonus(), 'f', 2) << ","
            << QString::number(emp->calculateTotalCompensation(), 'f', 2) << ","
            << Employee::statusToString(emp->getStatus()) << ","
            << emp->getJoiningDate().toString(Qt::ISODate) << ","
            << emp->getYearsOfService() << "\n";
    }

    file.close();
    return true;
}

bool FileHandler::exportToTxt(const QVector<Employee*> &employees,
                               const QString &txtPath) const
{
    QFile file(txtPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << "============================================================\n";
    out << "         EMPLOYEE MANAGEMENT SYSTEM - FULL REPORT\n";
    out << "  Generated: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
    out << "============================================================\n\n";

    for (int i = 0; i < employees.size(); ++i) {
        auto *emp = employees[i];
        out << QString("  Employee #%1\n").arg(i + 1);
        out << QString("  %-20s %s\n").arg("Name:").arg(emp->getName());
        out << QString("  %-20s %s\n").arg("ID:").arg(emp->getId());
        out << QString("  %-20s %s\n").arg("Role:").arg(emp->getRole());
        out << QString("  %-20s $%1\n").arg("Base Salary:").arg(emp->getBaseSalary(), 0, 'f', 2);
        out << QString("  %-20s $%1\n").arg("Bonus:").arg(emp->calculateBonus(), 0, 'f', 2);
        out << QString("  %-20s $%1\n").arg("Total:").arg(emp->calculateTotalCompensation(), 0, 'f', 2);
        out << QString("  %-20s %s\n").arg("Role Details:").arg(emp->getRoleSpecificInfo());
        out << "  ------------------------------------------------------------\n\n";
    }

    out << QString("TOTAL EMPLOYEES: %1\n").arg(employees.size());
    file.close();
    return true;
}

bool FileHandler::fileExists() const
{
    return QFile::exists(m_filePath);
}

bool FileHandler::createBackup() const
{
    if (!fileExists()) return false;
    QString backupPath = m_filePath + "." +
        QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".bak";
    return QFile::copy(m_filePath, backupPath);
}

QString FileHandler::getFilePath() const   { return m_filePath; }
void FileHandler::setFilePath(const QString &p) { m_filePath = p; }

QString FileHandler::getDefaultFilePath()
{
    return QCoreApplication::applicationDirPath() + "/" + DEFAULT_FILE;
}
