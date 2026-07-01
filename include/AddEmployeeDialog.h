#pragma once
#ifndef ADDEMPLOYEEDIALOG_H
#define ADDEMPLOYEEDIALOG_H

#include <QDialog>
#include <QTabWidget>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include "Employee.h"

// Dialog for adding/editing employees
class AddEmployeeDialog : public QDialog {
    Q_OBJECT

public:
    enum Mode { Add, Edit };

    explicit AddEmployeeDialog(QWidget *parent = nullptr, Mode mode = Add);
    explicit AddEmployeeDialog(Employee *emp, QWidget *parent = nullptr);
    ~AddEmployeeDialog() override = default;

    Employee* getEmployee() const;
    bool      isValid() const;

private slots:
    void onRoleChanged(int index);
    void onAccept();
    void onCancel();
    void validateInputs();

private:
    void setupUi();
    void setupBaseFields(QFormLayout *layout);
    void setupRoleSpecificFields();
    void setupDeveloperFields(QFormLayout *layout);
    void setupManagerFields(QFormLayout *layout);
    void setupDesignerFields(QFormLayout *layout);
    void setupAnalystFields(QFormLayout *layout);
    void populateFromEmployee(Employee *emp);
    Employee* buildEmployee() const;
    void applyStyles();
    bool validateFields();
    void showError(const QString &message);

    // Base fields
    QComboBox      *m_roleCombo;
    QLineEdit      *m_nameEdit;
    QLineEdit      *m_emailEdit;
    QLineEdit      *m_phoneEdit;
    QDoubleSpinBox *m_salarySpinBox;
    QDateEdit      *m_joiningDateEdit;
    QComboBox      *m_statusCombo;
    QComboBox      *m_deptCombo;

    // Developer fields
    QLineEdit  *m_languagesEdit;
    QComboBox  *m_specCombo;
    QComboBox  *m_expLevelCombo;
    QSpinBox   *m_projectsSpinBox;

    // Manager fields
    QSpinBox   *m_teamSizeSpinBox;
    QComboBox  *m_managerLevelCombo;
    QDoubleSpinBox *m_mgmtBonusSpinBox;

    // Designer fields
    QComboBox  *m_designSpecCombo;
    QLineEdit  *m_toolsEdit;
    QSpinBox   *m_portfolioSpinBox;
    QCheckBox  *m_remoteCheck;

    // Analyst fields
    QComboBox  *m_analyticsFieldCombo;
    QComboBox  *m_expertiseLevelCombo;
    QLineEdit  *m_certsEdit;
    QSpinBox   *m_reportsSpinBox;

    QStackedWidget *m_roleStack;
    QPushButton    *m_saveBtn;
    QPushButton    *m_cancelBtn;
    QLabel         *m_errorLabel;

    Mode      m_mode;
    Employee *m_editEmployee; // non-owning
    bool      m_valid;
};

#endif // ADDEMPLOYEEDIALOG_H
