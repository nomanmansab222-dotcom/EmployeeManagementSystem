#pragma once
#ifndef ANALYST_H
#define ANALYST_H

#include "Employee.h"
#include <QStringList>

// Analyst class - inherits from Employee (Inheritance)
class Analyst : public Employee {
private:
    QString     m_analyticsField;   // "Data", "Business", "Financial", "Systems"
    QStringList m_certifications;
    int         m_reportsGenerated;
    QString     m_expertiseLevel;   // "Entry", "Mid", "Expert"

public:
    Analyst();
    Analyst(int id, const QString &name, const QString &email,
            const QString &phone, double baseSalary,
            const QDate &joiningDate, const QString &field,
            const QString &expertise = "Mid");
    ~Analyst() override = default;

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

    // Analyst-specific
    QString     getAnalyticsField() const;
    QStringList getCertifications() const;
    int         getReportsGenerated() const;
    QString     getExpertiseLevel() const;

    void setAnalyticsField(const QString &field);
    void setCertifications(const QStringList &certs);
    void setReportsGenerated(int count);
    void setExpertiseLevel(const QString &level);
    void addCertification(const QString &cert);
};

#endif // ANALYST_H
