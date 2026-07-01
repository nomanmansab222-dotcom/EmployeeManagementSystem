#include "ReportsWidget.h"
#include "StyleManager.h"
#include "Utilities.h"
#include <QLabel>
#include <QPainter>
#include <algorithm>

ReportsWidget::ReportsWidget(EmployeeRepository *repo, QWidget *parent)
    : QWidget(parent), m_repo(repo)
{
    setupUi();
}

void ReportsWidget::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(20);

    // Title
    auto *titleLabel = new QLabel("📊  Analytics & Reports", this);
    titleLabel->setStyleSheet(QString(
        "color: %1; font-size: 22px; font-weight: 700; background: transparent;")
        .arg(StyleManager::TEXT_PRIMARY));
    mainLayout->addWidget(titleLabel);

    // Scroll area
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    auto *content = new QWidget(scroll);
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(20);

    // --- Top stat cards row ---
    auto *statsRow = new QHBoxLayout();
    statsRow->setSpacing(14);

    auto *card1 = createStatCard("Total Employees", "—", "in the system", "#4f46e5", "👥");
    auto *card2 = createStatCard("Total Payroll",   "—", "monthly cost",  "#10b981", "💰");
    auto *card3 = createStatCard("Avg Salary",      "—", "base salary",   "#f59e0b", "📈");
    auto *card4 = createStatCard("Active Staff",    "—", "currently active","#06b6d4","✅");

    m_totalEmpLabel   = card1->findChild<QLabel*>("valueLabel");
    m_totalPayrollLabel = card2->findChild<QLabel*>("valueLabel");
    m_avgSalaryLabel  = card3->findChild<QLabel*>("valueLabel");
    m_activeEmpLabel  = card4->findChild<QLabel*>("valueLabel");

    statsRow->addWidget(card1);
    statsRow->addWidget(card2);
    statsRow->addWidget(card3);
    statsRow->addWidget(card4);
    contentLayout->addLayout(statsRow);

    // --- Second row: role breakdown + salary stats ---
    auto *row2 = new QHBoxLayout();
    row2->setSpacing(14);

    m_breakdownContainer = new QWidget(content);
    auto *bdLayout = new QVBoxLayout(m_breakdownContainer);
    bdLayout->setContentsMargins(0,0,0,0);
    row2->addWidget(m_breakdownContainer, 1);
    row2->addWidget(createSalaryStatsCard(), 1);
    contentLayout->addLayout(row2);

    // --- Top earners ---
    m_topEarnersContainer = new QWidget(content);
    auto *teLayout = new QVBoxLayout(m_topEarnersContainer);
    teLayout->setContentsMargins(0,0,0,0);
    contentLayout->addWidget(m_topEarnersContainer);

    contentLayout->addStretch();
    scroll->setWidget(content);
    mainLayout->addWidget(scroll, 1);

    refresh();
}

QFrame* ReportsWidget::createStatCard(const QString &title, const QString &value,
                                       const QString &subtitle, const QString &color,
                                       const QString &icon)
{
    auto *card = new QFrame(this);
    card->setObjectName("statCard");
    card->setMinimumHeight(110);
    card->setStyleSheet(QString(
        "QFrame#statCard { background: %1; border: 1px solid %2; border-radius: 12px; "
        "border-left: 4px solid %3; }")
        .arg(StyleManager::SURFACE, StyleManager::BORDER, color));

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(4);

    // Header row
    auto *headerRow = new QHBoxLayout();
    auto *titleLbl = new QLabel(title, card);
    titleLbl->setStyleSheet(QString("color: %1; font-size: 11px; font-weight: 600; "
                                    "text-transform: uppercase; letter-spacing: 0.5px; background: transparent;")
                            .arg(StyleManager::TEXT_SECONDARY));

    auto *iconLbl = new QLabel(icon, card);
    iconLbl->setStyleSheet("font-size: 20px; background: transparent;");

    headerRow->addWidget(titleLbl);
    headerRow->addStretch();
    headerRow->addWidget(iconLbl);
    layout->addLayout(headerRow);

    auto *valueLbl = new QLabel(value, card);
    valueLbl->setObjectName("valueLabel");
    valueLbl->setStyleSheet(QString("color: %1; font-size: 24px; font-weight: 800; background: transparent;")
                            .arg(color));
    layout->addWidget(valueLbl);

    auto *subLbl = new QLabel(subtitle, card);
    subLbl->setStyleSheet(QString("color: %1; font-size: 11px; background: transparent;")
                          .arg(StyleManager::TEXT_SECONDARY));
    layout->addWidget(subLbl);

    return card;
}

QFrame* ReportsWidget::createSalaryStatsCard()
{
    auto *card = new QFrame(this);
    card->setObjectName("statCard");
    card->setStyleSheet(QString("QFrame#statCard { background: %1; border: 1px solid %2; border-radius: 12px; }")
                        .arg(StyleManager::SURFACE, StyleManager::BORDER));

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);

    auto *title = new QLabel("Salary Statistics", card);
    title->setStyleSheet(QString("color: %1; font-size: 14px; font-weight: 700; background: transparent;")
                         .arg(StyleManager::TEXT_PRIMARY));
    layout->addWidget(title);
    layout->addSpacing(10);

    auto addStat = [&](const QString &label, const QString &value, const QString &color){
        auto *row = new QHBoxLayout();
        auto *lbl = new QLabel(label, card);
        lbl->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent;")
                           .arg(StyleManager::TEXT_SECONDARY));
        auto *val = new QLabel(value, card);
        val->setStyleSheet(QString("color: %1; font-size: 13px; font-weight: 700; background: transparent;")
                           .arg(color));
        row->addWidget(lbl);
        row->addStretch();
        row->addWidget(val);
        layout->addLayout(row);
        // Divider
        auto *div = new QFrame(card);
        div->setFrameShape(QFrame::HLine);
        div->setStyleSheet(QString("color: %1;").arg(StyleManager::BORDER));
        layout->addWidget(div);
    };

    if (m_repo->count() > 0) {
        addStat("Highest Salary", Utilities::formatCurrency(m_repo->maxSalary()), "#a3e635");
        addStat("Lowest Salary",  Utilities::formatCurrency(m_repo->minSalary()), "#f87171");
        addStat("Average Salary", Utilities::formatCurrency(m_repo->averageSalary()), "#60a5fa");
        addStat("Total Payroll",  Utilities::formatCurrency(m_repo->totalPayroll()), "#4ade80");
    } else {
        auto *noData = new QLabel("No data available", card);
        noData->setStyleSheet(QString("color: %1;").arg(StyleManager::TEXT_SECONDARY));
        layout->addWidget(noData);
    }
    layout->addStretch();

    return card;
}

void ReportsWidget::refresh()
{
    if (m_totalEmpLabel)   m_totalEmpLabel->setText(QString::number(m_repo->count()));
    if (m_totalPayrollLabel) m_totalPayrollLabel->setText(Utilities::formatCurrency(m_repo->totalPayroll()));
    if (m_avgSalaryLabel)  m_avgSalaryLabel->setText(Utilities::formatCurrency(m_repo->averageSalary()));

    // Count active
    int active = m_repo->getByStatus(EmployeeStatus::Active).size();
    if (m_activeEmpLabel) m_activeEmpLabel->setText(QString::number(active));

    // Rebuild role breakdown card
    QLayoutItem *child;
    while ((child = m_breakdownContainer->layout()->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    m_breakdownContainer->layout()->addWidget(createRoleBreakdownCard());

    // Rebuild top earners
    while ((child = m_topEarnersContainer->layout()->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    m_topEarnersContainer->layout()->addWidget(createTopEarnersCard());
}

QFrame* ReportsWidget::createRoleBreakdownCard()
{
    auto *card = new QFrame(this);
    card->setObjectName("statCard");
    card->setStyleSheet(QString("QFrame#statCard { background: %1; border: 1px solid %2; border-radius: 12px; }")
                        .arg(StyleManager::SURFACE, StyleManager::BORDER));

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(10);

    auto *title = new QLabel("Role Distribution", card);
    title->setStyleSheet(QString("color: %1; font-size: 14px; font-weight: 700; background: transparent;")
                         .arg(StyleManager::TEXT_PRIMARY));
    layout->addWidget(title);

    int total = m_repo->count();
    for (const auto &role : {"Developer", "Manager", "Designer", "Analyst"}) {
        int cnt = m_repo->countByRole(role);
        double pct = total > 0 ? (100.0 * cnt / total) : 0.0;
        QString color = StyleManager::getRoleColor(role);

        auto *row = new QWidget(card);
        row->setStyleSheet("background: transparent;");
        auto *rowLayout = new QVBoxLayout(row);
        rowLayout->setContentsMargins(0, 0, 0, 0);
        rowLayout->setSpacing(4);

        auto *labelRow = new QHBoxLayout();
        auto *roleLbl = new QLabel(role, row);
        roleLbl->setStyleSheet(QString("color: %1; font-size: 12px; font-weight: 600; background: transparent;").arg(color));
        auto *cntLbl = new QLabel(QString("%1  (%2%)").arg(cnt).arg((int)pct), row);
        cntLbl->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent;")
                              .arg(StyleManager::TEXT_SECONDARY));
        labelRow->addWidget(roleLbl);
        labelRow->addStretch();
        labelRow->addWidget(cntLbl);
        rowLayout->addLayout(labelRow);

        // Progress bar
        auto *barBg = new QFrame(row);
        barBg->setFixedHeight(6);
        barBg->setStyleSheet(QString("background: %1; border-radius: 3px;").arg(StyleManager::SURFACE_ALT));
        // Inner fill
        auto *barFill = new QFrame(barBg);
        barFill->setFixedHeight(6);
        barFill->setStyleSheet(QString("background: %1; border-radius: 3px;").arg(color));
        barFill->setFixedWidth(qMax(4, (int)(pct * 2.5)));
        rowLayout->addWidget(barBg);

        layout->addWidget(row);
    }
    layout->addStretch();

    return card;
}

QFrame* ReportsWidget::createTopEarnersCard()
{
    auto *card = new QFrame(this);
    card->setObjectName("statCard");
    card->setStyleSheet(QString("QFrame#statCard { background: %1; border: 1px solid %2; border-radius: 12px; }")
                        .arg(StyleManager::SURFACE, StyleManager::BORDER));

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(10);

    auto *title = new QLabel("🏆  Top Earners (Total Compensation)", card);
    title->setStyleSheet(QString("color: %1; font-size: 14px; font-weight: 700; background: transparent;")
                         .arg(StyleManager::TEXT_PRIMARY));
    layout->addWidget(title);

    // Sort employees by total comp and take top 5
    auto emps = m_repo->getAllEmployees();
    std::sort(emps.begin(), emps.end(), [](Employee *a, Employee *b){
        return a->calculateTotalCompensation() > b->calculateTotalCompensation();
    });

    int topN = qMin(5, emps.size());
    for (int i = 0; i < topN; ++i) {
        auto *emp = emps[i];
        auto *row = new QWidget(card);
        row->setStyleSheet(QString("background: %1; border-radius: 8px;")
                           .arg(i % 2 == 0 ? StyleManager::BACKGROUND : StyleManager::SURFACE));
        auto *rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(12, 10, 12, 10);

        // Rank badge
        QString rankColors[] = {"#f59e0b","#94a3b8","#a16207","#475569","#475569"};
        auto *rankLbl = new QLabel(QString("#%1").arg(i+1), row);
        rankLbl->setFixedWidth(28);
        rankLbl->setStyleSheet(QString("color: %1; font-weight: 700; font-size: 13px; background: transparent;")
                               .arg(rankColors[i]));

        auto *nameLbl = new QLabel(emp->getName(), row);
        nameLbl->setStyleSheet(QString("color: %1; font-weight: 600; background: transparent;")
                               .arg(StyleManager::TEXT_PRIMARY));

        QString roleColor = StyleManager::getRoleColor(emp->getRole());
        auto *roleLbl = new QLabel(emp->getRole(), row);
        roleLbl->setStyleSheet(QString("color: %1; font-size: 11px; background: transparent;").arg(roleColor));

        auto *salLbl = new QLabel(Utilities::formatCurrency(emp->calculateTotalCompensation()), row);
        salLbl->setStyleSheet("color: #a3e635; font-weight: 700; background: transparent;");

        rowLayout->addWidget(rankLbl);
        rowLayout->addWidget(nameLbl, 1);
        rowLayout->addWidget(roleLbl);
        rowLayout->addWidget(salLbl);
        layout->addWidget(row);
    }

    if (topN == 0) {
        auto *noData = new QLabel("No employees to display.", card);
        noData->setStyleSheet(QString("color: %1;").arg(StyleManager::TEXT_SECONDARY));
        layout->addWidget(noData);
    }

    return card;
}
