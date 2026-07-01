#pragma once
#ifndef EMPLOYEEDETAILDIALOG_H
#define EMPLOYEEDETAILDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QScrollArea>
#include "Employee.h"

// Detail view dialog - shows full employee information
class EmployeeDetailDialog : public QDialog {
    Q_OBJECT

public:
    explicit EmployeeDetailDialog(Employee *emp, QWidget *parent = nullptr);
    ~EmployeeDetailDialog() override = default;

signals:
    void editRequested(int employeeId);

private:
    void setupUi(Employee *emp);
    QGroupBox* createBaseInfoGroup(Employee *emp);
    QGroupBox* createCompensationGroup(Employee *emp);
    QGroupBox* createRoleInfoGroup(Employee *emp);
    QLabel*    makeLabel(const QString &text, bool bold = false, int fontSize = -1);
    QWidget*   makeField(const QString &label, const QString &value);
    QWidget*   makeBadge(const QString &text, const QString &color);
    void       applyStyles();

    Employee *m_employee; // non-owning
};

#endif // EMPLOYEEDETAILDIALOG_H
