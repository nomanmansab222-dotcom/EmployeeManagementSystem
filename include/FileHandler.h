#pragma once
#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <QString>
#include <QVector>
#include <QJsonArray>
#include <QJsonDocument>
#include "Employee.h"

// FileHandler class - handles all file I/O (File Handling)
class FileHandler {
private:
    QString m_filePath;
    static const QString DEFAULT_FILE;

public:
    explicit FileHandler(const QString &filePath = "");
    ~FileHandler() = default;

    // File operations
    bool saveToJson(const QVector<Employee*> &employees) const;
    QJsonArray loadFromJson() const;

    bool exportToCsv(const QVector<Employee*> &employees,
                     const QString &csvPath) const;
    bool exportToTxt(const QVector<Employee*> &employees,
                     const QString &txtPath) const;

    bool fileExists() const;
    bool createBackup() const;

    QString getFilePath() const;
    void    setFilePath(const QString &path);

    static QString getDefaultFilePath();
};

#endif // FILEHANDLER_H
