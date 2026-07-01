#pragma once
#ifndef DEVELOPER_H
#define DEVELOPER_H

#include "Employee.h"
#include <QStringList>

// Developer class - inherits from Employee (Inheritance)
class Developer : public Employee {
private:
    QStringList m_programmingLanguages;
    QString     m_specialization;  // "Frontend", "Backend", "Full-Stack", "Mobile", "DevOps"
    int         m_experienceLevel; // 1=Junior, 2=Mid, 3=Senior, 4=Lead
    int         m_projectsCompleted;

public:
    Developer();
    Developer(int id, const QString &name, const QString &email,
              const QString &phone, double baseSalary,
              const QDate &joiningDate, const QStringList &languages,
              const QString &specialization, int expLevel = 2);
    ~Developer() override = default;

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

    // Developer-specific methods
    QStringList getProgrammingLanguages() const;
    QString     getSpecialization() const;
    int         getExperienceLevel() const;
    QString     getExperienceLevelString() const;
    int         getProjectsCompleted() const;

    void setProgrammingLanguages(const QStringList &langs);
    void setSpecialization(const QString &spec);
    void setExperienceLevel(int level);
    void setProjectsCompleted(int count);
    void addProgrammingLanguage(const QString &lang);
};

#endif // DEVELOPER_H
