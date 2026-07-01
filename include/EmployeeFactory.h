#pragma once
#ifndef EMPLOYEEFACTORY_H
#define EMPLOYEEFACTORY_H

#include <QJsonObject>
#include <QString>
#include "Employee.h"

// Factory class - creates Employee objects (Factory Pattern + Abstraction)
class EmployeeFactory {
public:
    // Factory method - returns Employee* based on role string
    static Employee* create(const QString &role);
    static Employee* createFromJson(const QJsonObject &json);
    static Employee* createDefault(const QString &role);

    // Type checking
    static bool isValidRole(const QString &role);
    static QStringList availableRoles();

    EmployeeFactory() = delete; // Non-instantiable factory
};

#endif // EMPLOYEEFACTORY_H
