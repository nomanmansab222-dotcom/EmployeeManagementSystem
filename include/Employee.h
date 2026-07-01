#pragma once
#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <QString>
#include <QJsonObject>
#include <QDate>
#include "IDisplayable.h"
#include "ISerializable.h"

// Enum for employee status
enum class EmployeeStatus {
    Active,
    OnLeave,
    Terminated
};

// Enum for department
enum class Department {
    Engineering,
    Management,
    Design,
    Analytics,
    HR,
    Finance
};

// Abstract base class - uses Abstraction, Encapsulation
class Employee : public IDisplayable, public ISerializable {
protected:
    // Encapsulated data members
    int         m_id;
    QString     m_name;
    QString     m_email;
    QString     m_phone;
    double      m_baseSalary;
    QDate       m_joiningDate;
    EmployeeStatus m_status;
    Department  m_department;

    // Static member - shared across all Employee instances
    static int s_totalEmployees;
    static int s_nextId;

public:
    // Constructors
    Employee();
    Employee(int id, const QString &name, const QString &email,
             const QString &phone, double baseSalary,
             const QDate &joiningDate, Department dept);
    virtual ~Employee();

    // Pure virtual methods (Dynamic Polymorphism via virtual dispatch)
    virtual QString getRole() const = 0;
    virtual double calculateBonus() const = 0;
    virtual double calculateTotalCompensation() const = 0;
    virtual QString getRoleSpecificInfo() const = 0;

    // Virtual methods with default implementations
    virtual void display() const override;
    virtual QString getDisplayName() const override;
    virtual QString getSummary() const override;

    // Serialization (ISerializable)
    virtual QJsonObject toJson() const override;
    virtual void fromJson(const QJsonObject &json) override;
    virtual QString serialize() const override;

    // Getters (Encapsulation)
    int         getId() const;
    QString     getName() const;
    QString     getEmail() const;
    QString     getPhone() const;
    double      getBaseSalary() const;
    QDate       getJoiningDate() const;
    EmployeeStatus getStatus() const;
    Department  getDepartment() const;
    int         getYearsOfService() const;

    // Setters (Encapsulation with validation)
    void setName(const QString &name);
    void setEmail(const QString &email);
    void setPhone(const QString &phone);
    void setBaseSalary(double salary);
    void setSalary(double salary);   // alias
    void setStatus(EmployeeStatus status);
    void setDepartment(Department dept);

    // Static methods
    static int getTotalEmployees();
    static int generateNextId();
    static void resetIdCounter(int val);

    // Utility conversions
    static QString statusToString(EmployeeStatus status);
    static EmployeeStatus stringToStatus(const QString &str);
    static QString departmentToString(Department dept);
    static Department stringToDepartment(const QString &str);
};

#endif // EMPLOYEE_H
