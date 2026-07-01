#include "AddEmployeeDialog.h"
#include "Manager.h"
#include "Developer.h"
#include "Designer.h"
#include "Analyst.h"
#include "StyleManager.h"
#include "Utilities.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QScrollArea>

AddEmployeeDialog::AddEmployeeDialog(QWidget *parent, Mode mode)
    : QDialog(parent), m_mode(mode), m_editEmployee(nullptr), m_valid(false)
{
    setWindowTitle(mode == Add ? "Add New Employee" : "Edit Employee");
    setMinimumSize(620, 680);
    setModal(true);
    setupUi();
    applyStyles();
}

AddEmployeeDialog::AddEmployeeDialog(Employee *emp, QWidget *parent)
    : QDialog(parent), m_mode(Edit), m_editEmployee(emp), m_valid(false)
{
    setWindowTitle("Edit Employee – " + emp->getName());
    setMinimumSize(620, 680);
    setModal(true);
    setupUi();
    populateFromEmployee(emp);
    applyStyles();
}

void AddEmployeeDialog::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // --- Header ---
    auto *header = new QWidget(this);
    header->setFixedHeight(72);
    header->setStyleSheet(QString("background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 %1, stop:1 %2); border-radius: 0;").arg("#4f46e5", "#06b6d4"));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(24, 0, 24, 0);

    auto *titleIcon = new QLabel(m_mode == Add ? "➕" : "✏️", header);
    titleIcon->setStyleSheet("font-size: 24px; background: transparent;");

    auto *titleLabel = new QLabel(m_mode == Add ? "Add New Employee" : "Edit Employee", header);
    titleLabel->setStyleSheet("color: white; font-size: 18px; font-weight: 700; background: transparent;");

    headerLayout->addWidget(titleIcon);
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    mainLayout->addWidget(header);

    // --- Scroll area for form ---
    auto *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    auto *formContainer = new QWidget(scrollArea);
    auto *formLayout = new QVBoxLayout(formContainer);
    formLayout->setContentsMargins(24, 20, 24, 20);
    formLayout->setSpacing(16);

    // Error label
    m_errorLabel = new QLabel("", this);
    m_errorLabel->setStyleSheet("color: #ef4444; background: rgba(239,68,68,0.1); "
                                "border: 1px solid #ef4444; border-radius: 6px; "
                                "padding: 8px 14px; font-size: 12px;");
    m_errorLabel->setVisible(false);
    m_errorLabel->setWordWrap(true);
    formLayout->addWidget(m_errorLabel);

    // Role selector
    auto *roleGroup = new QGroupBox("Employee Role", formContainer);
    auto *roleLayout = new QFormLayout(roleGroup);
    m_roleCombo = new QComboBox(roleGroup);
    m_roleCombo->addItems({"Developer", "Manager", "Designer", "Analyst"});
    roleLayout->addRow("Role Type:", m_roleCombo);
    formLayout->addWidget(roleGroup);

    // Base fields
    auto *baseGroup = new QGroupBox("Personal Information", formContainer);
    auto *baseFormLayout = new QFormLayout(baseGroup);
    setupBaseFields(baseFormLayout);
    formLayout->addWidget(baseGroup);

    // Role-specific fields (stacked)
    auto *roleSpecGroup = new QGroupBox("Role-Specific Information", formContainer);
    auto *roleSpecLayout = new QVBoxLayout(roleSpecGroup);
    m_roleStack = new QStackedWidget(roleSpecGroup);

    // Page 0: Developer
    auto *devPage = new QWidget();
    auto *devLayout = new QFormLayout(devPage);
    setupDeveloperFields(devLayout);
    m_roleStack->addWidget(devPage);

    // Page 1: Manager
    auto *mgrPage = new QWidget();
    auto *mgrLayout = new QFormLayout(mgrPage);
    setupManagerFields(mgrLayout);
    m_roleStack->addWidget(mgrPage);

    // Page 2: Designer
    auto *dsPage = new QWidget();
    auto *dsLayout = new QFormLayout(dsPage);
    setupDesignerFields(dsLayout);
    m_roleStack->addWidget(dsPage);

    // Page 3: Analyst
    auto *anPage = new QWidget();
    auto *anLayout = new QFormLayout(anPage);
    setupAnalystFields(anLayout);
    m_roleStack->addWidget(anPage);

    roleSpecLayout->addWidget(m_roleStack);
    formLayout->addWidget(roleSpecGroup);

    scrollArea->setWidget(formContainer);
    mainLayout->addWidget(scrollArea, 1);

    // --- Button bar ---
    auto *btnBar = new QWidget(this);
    btnBar->setStyleSheet(QString("background: %1; border-top: 1px solid %2;")
                          .arg(StyleManager::SURFACE, StyleManager::BORDER));
    auto *btnLayout = new QHBoxLayout(btnBar);
    btnLayout->setContentsMargins(24, 16, 24, 16);
    btnLayout->setSpacing(12);

    m_cancelBtn = new QPushButton("Cancel", btnBar);
    m_saveBtn   = new QPushButton(m_mode == Add ? "  Add Employee" : "  Save Changes", btnBar);
    m_saveBtn->setIcon(m_mode == Add ? QIcon() : QIcon());

    m_cancelBtn->setStyleSheet(StyleManager::getButtonSecondaryStyle());
    m_saveBtn->setStyleSheet(StyleManager::getButtonPrimaryStyle());
    m_cancelBtn->setFixedHeight(42);
    m_saveBtn->setFixedHeight(42);
    m_saveBtn->setMinimumWidth(160);

    btnLayout->addStretch();
    btnLayout->addWidget(m_cancelBtn);
    btnLayout->addWidget(m_saveBtn);
    btnBar->setFixedHeight(76);
    mainLayout->addWidget(btnBar);

    // Connections
    connect(m_roleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AddEmployeeDialog::onRoleChanged);
    connect(m_saveBtn,   &QPushButton::clicked, this, &AddEmployeeDialog::onAccept);
    connect(m_cancelBtn, &QPushButton::clicked, this, &AddEmployeeDialog::onCancel);

    // Initial stack page
    m_roleStack->setCurrentIndex(0);
}

void AddEmployeeDialog::setupBaseFields(QFormLayout *layout)
{
    m_nameEdit  = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("Full name");

    m_emailEdit = new QLineEdit(this);
    m_emailEdit->setPlaceholderText("email@company.com");

    m_phoneEdit = new QLineEdit(this);
    m_phoneEdit->setPlaceholderText("+1-555-0000");

    m_salarySpinBox = new QDoubleSpinBox(this);
    m_salarySpinBox->setRange(1000.0, 10000000.0);
    m_salarySpinBox->setValue(75000.0);
    m_salarySpinBox->setSingleStep(1000.0);
    m_salarySpinBox->setPrefix("$ ");
    m_salarySpinBox->setGroupSeparatorShown(true);
    m_salarySpinBox->setDecimals(2);

    m_joiningDateEdit = new QDateEdit(QDate::currentDate(), this);
    m_joiningDateEdit->setCalendarPopup(true);
    m_joiningDateEdit->setDisplayFormat("MMMM dd, yyyy");

    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItem("Active",     "Active");
    m_statusCombo->addItem("On Leave",   "On Leave");
    m_statusCombo->addItem("Terminated", "Terminated");

    m_deptCombo = new QComboBox(this);
    m_deptCombo->addItems({"Engineering","Management","Design","Analytics","HR","Finance"});

    layout->addRow("Full Name *", m_nameEdit);
    layout->addRow("Email Address *", m_emailEdit);
    layout->addRow("Phone Number", m_phoneEdit);
    layout->addRow("Base Salary *", m_salarySpinBox);
    layout->addRow("Joining Date", m_joiningDateEdit);
    layout->addRow("Status", m_statusCombo);
    layout->addRow("Department", m_deptCombo);
}

void AddEmployeeDialog::setupDeveloperFields(QFormLayout *layout)
{
    m_languagesEdit = new QLineEdit(this);
    m_languagesEdit->setPlaceholderText("e.g. C++, Python, Qt (comma-separated)");

    m_specCombo = new QComboBox(this);
    m_specCombo->addItems({"Backend", "Frontend", "Full-Stack", "Mobile", "DevOps", "Embedded"});

    m_expLevelCombo = new QComboBox(this);
    m_expLevelCombo->addItem("Junior",    1);
    m_expLevelCombo->addItem("Mid-Level", 2);
    m_expLevelCombo->addItem("Senior",    3);
    m_expLevelCombo->addItem("Lead",      4);
    m_expLevelCombo->setCurrentIndex(1);

    m_projectsSpinBox = new QSpinBox(this);
    m_projectsSpinBox->setRange(0, 9999);
    m_projectsSpinBox->setValue(0);

    layout->addRow("Programming Languages", m_languagesEdit);
    layout->addRow("Specialization", m_specCombo);
    layout->addRow("Experience Level", m_expLevelCombo);
    layout->addRow("Projects Completed", m_projectsSpinBox);
}

void AddEmployeeDialog::setupManagerFields(QFormLayout *layout)
{
    m_teamSizeSpinBox = new QSpinBox(this);
    m_teamSizeSpinBox->setRange(0, 500);
    m_teamSizeSpinBox->setValue(5);

    m_managerLevelCombo = new QComboBox(this);
    m_managerLevelCombo->addItems({"Junior", "Senior", "Director", "VP", "C-Level"});
    m_managerLevelCombo->setCurrentIndex(1);

    m_mgmtBonusSpinBox = new QDoubleSpinBox(this);
    m_mgmtBonusSpinBox->setRange(0, 500000);
    m_mgmtBonusSpinBox->setValue(5000);
    m_mgmtBonusSpinBox->setPrefix("$ ");
    m_mgmtBonusSpinBox->setSingleStep(500);

    layout->addRow("Team Size", m_teamSizeSpinBox);
    layout->addRow("Manager Level", m_managerLevelCombo);
    layout->addRow("Management Bonus", m_mgmtBonusSpinBox);
}

void AddEmployeeDialog::setupDesignerFields(QFormLayout *layout)
{
    m_designSpecCombo = new QComboBox(this);
    m_designSpecCombo->addItems({"UI/UX", "Graphic", "Motion", "Product", "Brand"});

    m_toolsEdit = new QLineEdit(this);
    m_toolsEdit->setPlaceholderText("e.g. Figma, Photoshop, Sketch");

    m_portfolioSpinBox = new QSpinBox(this);
    m_portfolioSpinBox->setRange(0, 9999);

    m_remoteCheck = new QCheckBox("Remote Employee", this);

    layout->addRow("Design Specialty", m_designSpecCombo);
    layout->addRow("Tools", m_toolsEdit);
    layout->addRow("Portfolio Count", m_portfolioSpinBox);
    layout->addRow("Work Arrangement", m_remoteCheck);
}

void AddEmployeeDialog::setupAnalystFields(QFormLayout *layout)
{
    m_analyticsFieldCombo = new QComboBox(this);
    m_analyticsFieldCombo->addItems({"Data", "Business", "Financial", "Systems", "Risk"});

    m_expertiseLevelCombo = new QComboBox(this);
    m_expertiseLevelCombo->addItems({"Entry", "Mid", "Expert"});
    m_expertiseLevelCombo->setCurrentIndex(1);

    m_certsEdit = new QLineEdit(this);
    m_certsEdit->setPlaceholderText("e.g. Google Analytics, AWS, CFA (comma-separated)");

    m_reportsSpinBox = new QSpinBox(this);
    m_reportsSpinBox->setRange(0, 99999);

    layout->addRow("Analytics Field", m_analyticsFieldCombo);
    layout->addRow("Expertise Level", m_expertiseLevelCombo);
    layout->addRow("Certifications", m_certsEdit);
    layout->addRow("Reports Generated", m_reportsSpinBox);
}

void AddEmployeeDialog::onRoleChanged(int index)
{
    m_roleStack->setCurrentIndex(index);
    // Auto-set department based on role
    if (index == 1) m_deptCombo->setCurrentText("Management");
    else if (index == 2) m_deptCombo->setCurrentText("Design");
    else if (index == 3) m_deptCombo->setCurrentText("Analytics");
    else m_deptCombo->setCurrentText("Engineering");
}

void AddEmployeeDialog::populateFromEmployee(Employee *emp)
{
    // Set role combo
    QString role = emp->getRole();
    int roleIdx = 0;
    if (role == "Manager")   roleIdx = 1;
    else if (role == "Designer") roleIdx = 2;
    else if (role == "Analyst")  roleIdx = 3;
    m_roleCombo->setCurrentIndex(roleIdx);
    m_roleStack->setCurrentIndex(roleIdx);

    m_nameEdit->setText(emp->getName());
    m_emailEdit->setText(emp->getEmail());
    m_phoneEdit->setText(emp->getPhone());
    m_salarySpinBox->setValue(emp->getBaseSalary());
    m_joiningDateEdit->setDate(emp->getJoiningDate());
    m_statusCombo->setCurrentText(Employee::statusToString(emp->getStatus()));
    m_deptCombo->setCurrentText(Employee::departmentToString(emp->getDepartment()));

    if (auto *dev = dynamic_cast<Developer*>(emp)) {
        m_languagesEdit->setText(dev->getProgrammingLanguages().join(", "));
        m_specCombo->setCurrentText(dev->getSpecialization());
        int lvl = dev->getExperienceLevel() - 1;
        m_expLevelCombo->setCurrentIndex(qBound(0, lvl, 3));
        m_projectsSpinBox->setValue(dev->getProjectsCompleted());
    } else if (auto *mgr = dynamic_cast<Manager*>(emp)) {
        m_teamSizeSpinBox->setValue(mgr->getTeamSize());
        m_managerLevelCombo->setCurrentText(mgr->getManagerLevel());
        m_mgmtBonusSpinBox->setValue(mgr->getManagementBonus());
    } else if (auto *ds = dynamic_cast<Designer*>(emp)) {
        m_designSpecCombo->setCurrentText(ds->getDesignSpecialty());
        m_toolsEdit->setText(ds->getTools().join(", "));
        m_portfolioSpinBox->setValue(ds->getPortfolioCount());
        m_remoteCheck->setChecked(ds->getIsRemote());
    } else if (auto *an = dynamic_cast<Analyst*>(emp)) {
        m_analyticsFieldCombo->setCurrentText(an->getAnalyticsField());
        m_expertiseLevelCombo->setCurrentText(an->getExpertiseLevel());
        m_certsEdit->setText(an->getCertifications().join(", "));
        m_reportsSpinBox->setValue(an->getReportsGenerated());
    }
}

bool AddEmployeeDialog::validateFields()
{
    if (!Utilities::isValidName(m_nameEdit->text())) {
        showError("Please enter a valid name (at least 2 characters).");
        return false;
    }
    if (!m_emailEdit->text().isEmpty() && !Utilities::isValidEmail(m_emailEdit->text())) {
        showError("Please enter a valid email address.");
        return false;
    }
    if (!Utilities::isValidSalary(m_salarySpinBox->value())) {
        showError("Salary must be between $1,000 and $10,000,000.");
        return false;
    }
    return true;
}

void AddEmployeeDialog::onAccept()
{
    if (!validateFields()) return;
    m_valid = true;
    m_errorLabel->setVisible(false);
    accept();
}

void AddEmployeeDialog::onCancel()
{
    m_valid = false;
    reject();
}

void AddEmployeeDialog::showError(const QString &message)
{
    m_errorLabel->setText("⚠  " + message);
    m_errorLabel->setVisible(true);
}

void AddEmployeeDialog::validateInputs() {}

Employee* AddEmployeeDialog::buildEmployee() const
{
    QString role = m_roleCombo->currentText();
    int id = (m_mode == Edit && m_editEmployee) ? m_editEmployee->getId()
                                                 : Employee::generateNextId();
    QString name   = m_nameEdit->text().trimmed();
    QString email  = m_emailEdit->text().trimmed();
    QString phone  = m_phoneEdit->text().trimmed();
    double salary  = m_salarySpinBox->value();
    QDate date     = m_joiningDateEdit->date();
    auto status    = Employee::stringToStatus(m_statusCombo->currentText());
    auto dept      = Employee::stringToDepartment(m_deptCombo->currentText());

    Employee *emp = nullptr;

    if (role == "Developer") {
        auto *dev = new Developer(id, name, email, phone, salary, date,
            Utilities::splitCsv(m_languagesEdit->text()),
            m_specCombo->currentText(),
            m_expLevelCombo->currentData().toInt());
        dev->setProjectsCompleted(m_projectsSpinBox->value());
        emp = dev;
    } else if (role == "Manager") {
        auto *mgr = new Manager(id, name, email, phone, salary, date,
            m_teamSizeSpinBox->value(),
            m_managerLevelCombo->currentText());
        mgr->setManagementBonus(m_mgmtBonusSpinBox->value());
        emp = mgr;
    } else if (role == "Designer") {
        auto *ds = new Designer(id, name, email, phone, salary, date,
            m_designSpecCombo->currentText(),
            Utilities::splitCsv(m_toolsEdit->text()),
            m_remoteCheck->isChecked());
        ds->setPortfolioCount(m_portfolioSpinBox->value());
        emp = ds;
    } else if (role == "Analyst") {
        auto *an = new Analyst(id, name, email, phone, salary, date,
            m_analyticsFieldCombo->currentText(),
            m_expertiseLevelCombo->currentText());
        an->setCertifications(Utilities::splitCsv(m_certsEdit->text()));
        an->setReportsGenerated(m_reportsSpinBox->value());
        emp = an;
    }

    if (emp) {
        emp->setStatus(status);
        emp->setDepartment(dept);
    }

    return emp;
}

Employee* AddEmployeeDialog::getEmployee() const
{
    return m_valid ? buildEmployee() : nullptr;
}

bool AddEmployeeDialog::isValid() const { return m_valid; }

void AddEmployeeDialog::applyStyles()
{
    setStyleSheet(StyleManager::getAppStyleSheet() + StyleManager::getInputStyle());

    // Style all groupboxes
    QString gbStyle = QString(
        "QGroupBox { color: %1; border: 1px solid %2; border-radius: 10px; "
        "margin-top: 14px; padding: 14px 12px 10px 12px; font-weight: 600; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; "
        "color: %3; font-size: 11px; text-transform: uppercase; letter-spacing: 0.5px; }"
    ).arg(StyleManager::TEXT_PRIMARY, StyleManager::BORDER, StyleManager::PRIMARY_LIGHT);
    findChild<QScrollArea*>()->widget()->setStyleSheet(gbStyle);
}
