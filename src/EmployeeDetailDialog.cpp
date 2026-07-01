#include "EmployeeDetailDialog.h"
#include "StyleManager.h"
#include "Utilities.h"
#include <QScrollArea>

EmployeeDetailDialog::EmployeeDetailDialog(Employee *emp, QWidget *parent)
    : QDialog(parent), m_employee(emp)
{
    setWindowTitle("Employee Profile – " + emp->getName());
    setMinimumSize(560, 640);
    setModal(true);
    setupUi(emp);
    applyStyles();
}

void EmployeeDetailDialog::setupUi(Employee *emp)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // --- Hero header ---
    auto *hero = new QWidget(this);
    hero->setFixedHeight(140);
    QString roleColor = StyleManager::getRoleColor(emp->getRole());
    hero->setStyleSheet(QString(
        "background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "stop:0 %1, stop:1 %2); border-radius: 0;"
    ).arg(StyleManager::BACKGROUND, roleColor));

    auto *heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(28, 20, 28, 20);
    heroLayout->setSpacing(18);

    // Avatar circle
    auto *avatar = new QLabel(emp->getName().isEmpty() ? "?" :
                              QString(emp->getName()[0].toUpper()), hero);
    avatar->setFixedSize(80, 80);
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setStyleSheet(QString(
        "background-color: %1; color: white; border-radius: 40px; "
        "font-size: 32px; font-weight: 700; border: 3px solid rgba(255,255,255,0.3);"
    ).arg(roleColor));

    auto *infoWidget = new QWidget(hero);
    auto *infoLayout = new QVBoxLayout(infoWidget);
    infoLayout->setContentsMargins(0, 0, 0, 0);
    infoLayout->setSpacing(4);
    infoWidget->setStyleSheet("background: transparent;");

    auto *nameLabel = makeLabel(emp->getName(), true, 22);
    nameLabel->setStyleSheet("color: white; font-size: 22px; font-weight: 700; background: transparent;");

    auto *roleLabel = makeLabel(emp->getRole());
    roleLabel->setStyleSheet(QString(
        "color: white; background: rgba(255,255,255,0.2); border-radius: 4px; "
        "padding: 2px 10px; font-size: 12px; font-weight: 600;"
    ));

    auto *idLabel = makeLabel(QString("ID: #%1").arg(emp->getId()));
    idLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 12px; background: transparent;");

    infoLayout->addWidget(nameLabel);
    auto *roleBadgeRow = new QHBoxLayout();
    roleBadgeRow->addWidget(roleLabel);
    roleBadgeRow->addStretch();
    infoLayout->addLayout(roleBadgeRow);
    infoLayout->addWidget(idLabel);

    // Edit button
    auto *editBtn = new QPushButton("✏ Edit", hero);
    editBtn->setStyleSheet(
        "QPushButton { background: rgba(255,255,255,0.2); color: white; border: 1px solid rgba(255,255,255,0.4);"
        "border-radius: 8px; padding: 8px 18px; font-weight: 600; }"
        "QPushButton:hover { background: rgba(255,255,255,0.35); }"
    );
    editBtn->setFixedHeight(38);
    connect(editBtn, &QPushButton::clicked, [this](){
        emit editRequested(m_employee->getId());
        accept();
    });

    heroLayout->addWidget(avatar);
    heroLayout->addWidget(infoWidget, 1);
    heroLayout->addWidget(editBtn);
    mainLayout->addWidget(hero);

    // --- Scrollable content ---
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget(scroll);
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(24, 20, 24, 20);
    contentLayout->setSpacing(16);

    contentLayout->addWidget(createBaseInfoGroup(emp));
    contentLayout->addWidget(createCompensationGroup(emp));
    contentLayout->addWidget(createRoleInfoGroup(emp));
    contentLayout->addStretch();

    scroll->setWidget(content);
    mainLayout->addWidget(scroll, 1);

    // --- Close button ---
    auto *btnBar = new QWidget(this);
    btnBar->setFixedHeight(68);
    btnBar->setStyleSheet(QString("background:%1; border-top:1px solid %2;")
                          .arg(StyleManager::SURFACE, StyleManager::BORDER));
    auto *btnLayout = new QHBoxLayout(btnBar);
    btnLayout->setContentsMargins(24, 0, 24, 0);

    auto *closeBtn = new QPushButton("Close", btnBar);
    closeBtn->setStyleSheet(StyleManager::getButtonSecondaryStyle());
    closeBtn->setFixedSize(120, 40);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    btnLayout->addStretch();
    btnLayout->addWidget(closeBtn);
    mainLayout->addWidget(btnBar);
}

QGroupBox* EmployeeDetailDialog::createBaseInfoGroup(Employee *emp)
{
    auto *group = new QGroupBox("Personal & Employment Details", this);
    auto *layout = new QVBoxLayout(group);
    layout->setSpacing(8);

    auto addField = [&](const QString &label, const QString &value){
        layout->addWidget(makeField(label, value));
    };

    addField("Status",       Employee::statusToString(emp->getStatus()));
    addField("Department",   Employee::departmentToString(emp->getDepartment()));
    addField("Email",        emp->getEmail().isEmpty() ? "—" : emp->getEmail());
    addField("Phone",        emp->getPhone().isEmpty() ? "—" : emp->getPhone());
    addField("Joined",       Utilities::formatDate(emp->getJoiningDate()));
    addField("Years of Service", QString("%1 year(s)").arg(emp->getYearsOfService()));

    return group;
}

QGroupBox* EmployeeDetailDialog::createCompensationGroup(Employee *emp)
{
    auto *group = new QGroupBox("Compensation", this);
    auto *layout = new QVBoxLayout(group);
    layout->setSpacing(8);

    layout->addWidget(makeField("Base Salary",
        Utilities::formatCurrency(emp->getBaseSalary())));
    layout->addWidget(makeField("Performance Bonus",
        Utilities::formatCurrency(emp->calculateBonus())));

    // Total with highlight
    auto *totalRow = new QWidget(group);
    totalRow->setStyleSheet(QString(
        "background: rgba(163,230,53,0.08); border: 1px solid rgba(163,230,53,0.3);"
        "border-radius: 8px;"));
    auto *totalLayout = new QHBoxLayout(totalRow);
    totalLayout->setContentsMargins(14, 10, 14, 10);

    auto *totalLbl = new QLabel("Total Compensation", totalRow);
    totalLbl->setStyleSheet("color: #94a3b8; font-size: 13px; background: transparent;");
    auto *totalVal = new QLabel(Utilities::formatCurrency(emp->calculateTotalCompensation()),
                                totalRow);
    totalVal->setStyleSheet("color: #a3e635; font-size: 16px; font-weight: 700; background: transparent;");

    totalLayout->addWidget(totalLbl);
    totalLayout->addStretch();
    totalLayout->addWidget(totalVal);
    layout->addWidget(totalRow);

    return group;
}

QGroupBox* EmployeeDetailDialog::createRoleInfoGroup(Employee *emp)
{
    auto *group = new QGroupBox(emp->getRole() + " Details", this);
    auto *layout = new QVBoxLayout(group);
    layout->setSpacing(8);

    // Parse role-specific info string into fields
    QString info = emp->getRoleSpecificInfo();
    QStringList parts = info.split("|");
    for (const auto &part : parts) {
        QStringList kv = part.split(":");
        if (kv.size() >= 2) {
            layout->addWidget(makeField(kv[0].trimmed(), kv.mid(1).join(":").trimmed()));
        }
    }

    return group;
}

QLabel* EmployeeDetailDialog::makeLabel(const QString &text, bool bold, int fontSize)
{
    auto *lbl = new QLabel(text, this);
    lbl->setStyleSheet(QString("color: %1; background: transparent; %2 %3")
        .arg(StyleManager::TEXT_PRIMARY)
        .arg(bold ? "font-weight: 700;" : "")
        .arg(fontSize > 0 ? QString("font-size: %1px;").arg(fontSize) : ""));
    return lbl;
}

QWidget* EmployeeDetailDialog::makeField(const QString &label, const QString &value)
{
    auto *row = new QWidget(this);
    row->setStyleSheet(QString(
        "background: %1; border-radius: 8px;").arg(StyleManager::SURFACE));
    auto *layout = new QHBoxLayout(row);
    layout->setContentsMargins(14, 10, 14, 10);

    auto *lblWidget = new QLabel(label, row);
    lblWidget->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent;")
                             .arg(StyleManager::TEXT_SECONDARY));
    lblWidget->setFixedWidth(160);

    auto *valWidget = new QLabel(value, row);
    valWidget->setStyleSheet(QString("color: %1; font-weight: 600; background: transparent;")
                             .arg(StyleManager::TEXT_PRIMARY));
    valWidget->setWordWrap(true);

    layout->addWidget(lblWidget);
    layout->addWidget(valWidget, 1);
    return row;
}

void EmployeeDetailDialog::applyStyles()
{
    setStyleSheet(StyleManager::getAppStyleSheet() +
        QString("QGroupBox { color: %1; border: 1px solid %2; border-radius: 10px; "
                "margin-top: 14px; padding: 14px; font-weight: 600; font-size: 13px; }"
                "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; "
                "color: %3; font-size: 11px; text-transform: uppercase; }")
        .arg(StyleManager::TEXT_PRIMARY, StyleManager::BORDER, StyleManager::PRIMARY_LIGHT));
}
