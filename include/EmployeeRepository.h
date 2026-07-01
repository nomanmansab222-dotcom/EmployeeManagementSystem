#pragma once
#ifndef EMPLOYEEREPOSITORY_H
#define EMPLOYEEREPOSITORY_H

#include <QVector>
#include <QString>
#include <QObject>
#include <functional>
#include "Employee.h"
#include "FileHandler.h"

// Repository class - manages collection of employees
// Encapsulates all CRUD operations and data persistence
class EmployeeRepository : public QObject {
    Q_OBJECT

private:
    QVector<Employee*> m_employees;
    FileHandler        m_fileHandler;
    bool               m_isDirty; // unsaved changes flag

public:
    explicit EmployeeRepository(QObject *parent = nullptr);
    ~EmployeeRepository() override;

    // CRUD Operations
    bool        addEmployee(Employee *emp);
    bool        removeEmployee(int id);
    bool        updateEmployee(int id, Employee *updated);
    Employee*   findById(int id) const;
    Employee*   findByName(const QString &name) const;

    // Query / filter methods
    QVector<Employee*> getAllEmployees() const;
    QVector<Employee*> getByRole(const QString &role) const;
    QVector<Employee*> getByDepartment(Department dept) const;
    QVector<Employee*> getByStatus(EmployeeStatus status) const;
    QVector<Employee*> search(const QString &query) const;
    QVector<Employee*> filter(std::function<bool(Employee*)> predicate) const;

    // Sort
    void sortBy(const QString &field, Qt::SortOrder order = Qt::AscendingOrder);

    // Statistics
    int    count() const;
    double averageSalary() const;
    double totalPayroll() const;
    int    countByRole(const QString &role) const;
    double maxSalary() const;
    double minSalary() const;

    // File I/O
    bool load();
    bool save();
    bool exportCsv(const QString &path);
    bool isDirty() const;

    // Seed sample data for demo
    void seedSampleData();

signals:
    void dataChanged();
    void employeeAdded(int id);
    void employeeRemoved(int id);
    void employeeUpdated(int id);
    void errorOccurred(const QString &message);
};

#endif // EMPLOYEEREPOSITORY_H
