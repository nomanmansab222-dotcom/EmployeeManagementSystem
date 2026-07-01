#pragma once
#ifndef DESIGNER_H
#define DESIGNER_H

#include "Employee.h"
#include <QStringList>

// Designer class - inherits from Employee (Inheritance)
class Designer : public Employee {
private:
    QString     m_designSpecialty;  // "UI/UX", "Graphic", "Motion", "Product"
    QStringList m_tools;            // "Figma", "Photoshop", etc.
    int         m_portfolioCount;
    bool        m_isRemote;

public:
    Designer();
    Designer(int id, const QString &name, const QString &email,
             const QString &phone, double baseSalary,
             const QDate &joiningDate, const QString &specialty,
             const QStringList &tools, bool isRemote = false);
    ~Designer() override = default;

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

    // Designer-specific
    QString     getDesignSpecialty() const;
    QStringList getTools() const;
    int         getPortfolioCount() const;
    bool        getIsRemote() const;

    void setDesignSpecialty(const QString &specialty);
    void setTools(const QStringList &tools);
    void setPortfolioCount(int count);
    void setIsRemote(bool remote);
};

#endif // DESIGNER_H
