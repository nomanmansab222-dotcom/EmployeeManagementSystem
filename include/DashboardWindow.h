#pragma once
#ifndef DASHBOARDWINDOW_H
#define DASHBOARDWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QSortFilterProxyModel>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QSplitter>
#include <QStatusBar>
#include <QToolBar>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QTimer>
#include "EmployeeRepository.h"
#include "EmployeeTableModel.h"
#include "SearchFilterWidget.h"
#include "ReportsWidget.h"

// Main application window
class DashboardWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit DashboardWindow(QWidget *parent = nullptr);
    ~DashboardWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    // Toolbar / Menu actions
    void onAddEmployee();
    void onEditEmployee();
    void onDeleteEmployee();
    void onViewDetails();
    void onSaveData();
    void onExportCsv();
    void onRefreshData();
    void onShowReports();
    void onShowEmployeeTable();
    void onAbout();

    // Table interactions
    void onTableDoubleClicked(const QModelIndex &index);
    void onTableSelectionChanged();
    void onFilterChanged();
    void onSortIndicatorChanged(int logicalIndex, Qt::SortOrder order);

    // Repository signals
    void onDataChanged();
    void onErrorOccurred(const QString &message);

    // Status bar
    void updateStatusBar();

private:
    void setupMenuBar();
    void setupToolBar();
    void setupSidebar();
    void setupCentralWidget();
    void setupStatusBar();
    void setupConnections();
    void applyStyles();
    void updateActionStates();
    void refreshTable();
    void showNotification(const QString &msg, const QString &type = "info");

    // UI Components
    QWidget          *m_sidebar;
    QStackedWidget   *m_mainStack;
    QWidget          *m_employeePage;
    ReportsWidget    *m_reportsPage;

    QTableView            *m_tableView;
    EmployeeTableModel    *m_tableModel;
    QSortFilterProxyModel *m_proxyModel;
    SearchFilterWidget    *m_searchWidget;

    // Sidebar nav buttons
    QPushButton *m_navEmployees;
    QPushButton *m_navReports;

    // Top stat labels
    QLabel *m_statTotal;
    QLabel *m_statPayroll;
    QLabel *m_statAvgSalary;

    // Actions
    QAction *m_addAction;
    QAction *m_editAction;
    QAction *m_deleteAction;
    QAction *m_viewAction;
    QAction *m_saveAction;
    QAction *m_exportAction;
    QAction *m_refreshAction;

    // Notification label
    QLabel  *m_notifLabel;
    QTimer  *m_notifTimer;

    // Data
    EmployeeRepository *m_repo;
};

#endif // DASHBOARDWINDOW_H
