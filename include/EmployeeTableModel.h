#pragma once
#ifndef EMPLOYEETABLEMODEL_H
#define EMPLOYEETABLEMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include "Employee.h"

// Custom Qt table model - implements MVC pattern
class EmployeeTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Column {
        COL_ID = 0,
        COL_NAME,
        COL_ROLE,
        COL_DEPARTMENT,
        COL_EMAIL,
        COL_SALARY,
        COL_BONUS,
        COL_TOTAL_COMP,
        COL_STATUS,
        COL_JOINING_DATE,
        COL_YEARS,
        COLUMN_COUNT
    };

    explicit EmployeeTableModel(QObject *parent = nullptr);

    // QAbstractTableModel overrides
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    // Data management
    void setEmployees(const QVector<Employee*> &employees);
    void refreshData(const QVector<Employee*> &employees);
    Employee* getEmployee(int row) const;
    int findRow(int employeeId) const;

private:
    QVector<Employee*> m_employees;
    QStringList        m_headers;
};

#endif // EMPLOYEETABLEMODEL_H
