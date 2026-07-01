#pragma once
#ifndef REPORTSWIDGET_H
#define REPORTSWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QScrollArea>
#include "EmployeeRepository.h"

// Reports/Analytics widget - shows statistics and summaries
class ReportsWidget : public QWidget {
    Q_OBJECT

public:
    explicit ReportsWidget(EmployeeRepository *repo, QWidget *parent = nullptr);
    ~ReportsWidget() override = default;

public slots:
    void refresh();

private:
    void setupUi();
    void buildLayout();
    QFrame* createStatCard(const QString &title, const QString &value,
                           const QString &subtitle, const QString &color,
                           const QString &icon);
    QFrame* createRoleBreakdownCard();
    QFrame* createSalaryStatsCard();
    QFrame* createDeptBreakdownCard();
    QFrame* createTopEarnersCard();
    void    updateStatCards();
    void    applyStyles();

    EmployeeRepository *m_repo; // non-owning

    // Stat card labels (updated on refresh)
    QLabel *m_totalEmpLabel;
    QLabel *m_totalPayrollLabel;
    QLabel *m_avgSalaryLabel;
    QLabel *m_activeEmpLabel;
    QWidget *m_breakdownContainer;
    QWidget *m_topEarnersContainer;
};

#endif // REPORTSWIDGET_H
