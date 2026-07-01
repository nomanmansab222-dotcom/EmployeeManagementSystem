#pragma once
#ifndef MANAGER_H
#define MANAGER_H

#include "Employee.h"
#include <QString>
#include <QStringList>

// Manager class - inherits from Employee (Inheritance)
class Manager : public Employee {
private:
    int         m_teamSize;
    double      m_managementBonus;
    QString     m_managerLevel;   // "Junior", "Senior", "Director"
    QStringList m_teamMemberIds;

public:
    Manager();
    Manager(int id, const QString &name, const QString &email,
            const QString &phone, double baseSalary,
            const QDate &joiningDate, int teamSize,
            const QString &level = "Senior");
    ~Manager() override = default;

    // Dynamic Polymorphism - override pure virtuals
    QString getRole() const override;
    double  calculateBonus() const override;
    double  calculateTotalCompensation() const override;
    QString getRoleSpecificInfo() const override;

    // Override display
    void    display() const override;
    QString getSummary() const override;

    // Serialization overrides
    QJsonObject toJson() const override;
    void fromJson(const QJsonObject &json) override;

    // Manager-specific methods
    int     getTeamSize() const;
    QString getManagerLevel() const;
    double  getManagementBonus() const;
    void    setTeamSize(int size);
    void    setManagerLevel(const QString &level);
    void    setManagementBonus(double bonus);
    void    addTeamMember(const QString &memberId);
    QStringList getTeamMemberIds() const;
};

#endif // MANAGER_H
