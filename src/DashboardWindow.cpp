#include "DashboardWindow.h"
#include "AddEmployeeDialog.h"
#include "EmployeeDetailDialog.h"
#include "StyleManager.h"
#include "Utilities.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>
#include <QDateTime>
#include <QLabel>
#include <QFrame>
#include <QToolBar>
#include <algorithm>

// ─────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────
DashboardWindow::DashboardWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_repo         = new EmployeeRepository(this);
    m_tableModel   = new EmployeeTableModel(this);
    m_proxyModel   = new QSortFilterProxyModel(this);
    m_notifTimer   = new QTimer(this);

    m_proxyModel->setSourceModel(m_tableModel);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxyModel->setSortRole(Qt::UserRole);

    setWindowTitle("Employee Management System");
    setMinimumSize(1280, 760);
    resize(1440, 840);

    setupMenuBar();
    setupToolBar();
    setupCentralWidget();
    setupStatusBar();
    setupConnections();
    applyStyles();
    refreshTable();
    updateStatusBar();
}

DashboardWindow::~DashboardWindow()
{
    m_repo->save();
}

// ─────────────────────────────────────────────
//  Setup helpers
// ─────────────────────────────────────────────
void DashboardWindow::setupMenuBar()
{
    auto *fileMenu = menuBar()->addMenu("&File");

    m_saveAction   = fileMenu->addAction("💾  Save Data",         this, &DashboardWindow::onSaveData,   QKeySequence::Save);
    m_exportAction = fileMenu->addAction("📤  Export to CSV…",    this, &DashboardWindow::onExportCsv);
    fileMenu->addSeparator();
    fileMenu->addAction("❌  Exit", qApp, &QApplication::quit, QKeySequence::Quit);

    auto *empMenu = menuBar()->addMenu("&Employees");
    m_addAction    = empMenu->addAction("➕  Add Employee",       this, &DashboardWindow::onAddEmployee,  QKeySequence::New);
    m_editAction   = empMenu->addAction("✏️  Edit Employee",      this, &DashboardWindow::onEditEmployee);
    m_deleteAction = empMenu->addAction("🗑  Delete Employee",    this, &DashboardWindow::onDeleteEmployee, QKeySequence::Delete);
    empMenu->addSeparator();
    m_viewAction   = empMenu->addAction("👁  View Details",       this, &DashboardWindow::onViewDetails);
    m_refreshAction= empMenu->addAction("🔄  Refresh",            this, &DashboardWindow::onRefreshData,  QKeySequence::Refresh);

    auto *viewMenu = menuBar()->addMenu("&View");
    viewMenu->addAction("📊  Employee Table",  this, &DashboardWindow::onShowEmployeeTable);
    viewMenu->addAction("📈  Reports",         this, &DashboardWindow::onShowReports);

    auto *helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction("ℹ️  About",           this, &DashboardWindow::onAbout);
}

void DashboardWindow::setupToolBar()
{
    auto *tb = addToolBar("Main Toolbar");
    tb->setMovable(false);
    tb->setIconSize(QSize(18, 18));
    tb->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    tb->setStyleSheet(QString(
        "QToolBar { background: %1; border-bottom: 1px solid %2; padding: 6px 12px; spacing: 6px; }"
        "QToolButton { color: %3; background: transparent; border: none; border-radius: 7px; "
        "padding: 8px 14px; font-size: 13px; font-weight: 600; }"
        "QToolButton:hover { background: %4; }"
        "QToolButton:pressed { background: %5; }"
        "QToolButton:disabled { color: %6; }"
    ).arg(StyleManager::SURFACE, StyleManager::BORDER,
          StyleManager::TEXT_PRIMARY, StyleManager::SURFACE_ALT,
          StyleManager::BORDER, StyleManager::TEXT_SECONDARY));

    tb->addAction(m_addAction);
    tb->addAction(m_editAction);
    tb->addAction(m_deleteAction);
    tb->addSeparator();
    tb->addAction(m_viewAction);
    tb->addSeparator();
    tb->addAction(m_saveAction);
    tb->addAction(m_exportAction);
    tb->addSeparator();
    tb->addAction(m_refreshAction);
}

void DashboardWindow::setupSidebar()
{
    m_sidebar = new QWidget(this);
    m_sidebar->setObjectName("sidebar");
    m_sidebar->setFixedWidth(220);
    m_sidebar->setStyleSheet(StyleManager::getSidebarStyle());

    auto *layout = new QVBoxLayout(m_sidebar);
    layout->setContentsMargins(12, 20, 12, 20);
    layout->setSpacing(6);

    // Logo / App name
    auto *logoWidget = new QWidget(m_sidebar);
    logoWidget->setStyleSheet("background: transparent;");
    auto *logoLayout = new QVBoxLayout(logoWidget);
    logoLayout->setContentsMargins(8, 0, 8, 16);
    logoLayout->setSpacing(2);

    auto *logoIcon = new QLabel("🏢", logoWidget);
    logoIcon->setStyleSheet("font-size: 32px; background: transparent;");

    auto *logoTitle = new QLabel("EMS Pro", logoWidget);
    logoTitle->setStyleSheet(QString("color: %1; font-size: 18px; font-weight: 800; background: transparent;")
                             .arg(StyleManager::TEXT_PRIMARY));

    auto *logoSub = new QLabel("Employee Management", logoWidget);
    logoSub->setStyleSheet(QString("color: %1; font-size: 11px; background: transparent;")
                           .arg(StyleManager::TEXT_SECONDARY));

    logoLayout->addWidget(logoIcon);
    logoLayout->addWidget(logoTitle);
    logoLayout->addWidget(logoSub);
    layout->addWidget(logoWidget);

    // Divider
    auto *div = new QFrame(m_sidebar);
    div->setFrameShape(QFrame::HLine);
    div->setStyleSheet(QString("color: %1;").arg(StyleManager::BORDER));
    layout->addWidget(div);
    layout->addSpacing(8);

    // Nav section label
    auto *navLabel = new QLabel("NAVIGATION", m_sidebar);
    navLabel->setStyleSheet(QString(
        "color: %1; font-size: 10px; font-weight: 700; letter-spacing: 1px; background: transparent; padding: 0 8px;")
        .arg(StyleManager::TEXT_SECONDARY));
    layout->addWidget(navLabel);

    // Nav buttons
    m_navEmployees = new QPushButton("👥  Employees", m_sidebar);
    m_navReports   = new QPushButton("📊  Reports",   m_sidebar);

    for (auto *btn : {m_navEmployees, m_navReports}) {
        btn->setObjectName("navBtn");
        btn->setCheckable(true);
        btn->setFixedHeight(44);
        btn->setCursor(Qt::PointingHandCursor);
        layout->addWidget(btn);
    }
    m_navEmployees->setChecked(true);

    layout->addStretch();

    // Bottom stats
    auto *statsDiv = new QFrame(m_sidebar);
    statsDiv->setFrameShape(QFrame::HLine);
    statsDiv->setStyleSheet(QString("color: %1;").arg(StyleManager::BORDER));
    layout->addWidget(statsDiv);

    auto *statsContainer = new QWidget(m_sidebar);
    statsContainer->setStyleSheet(QString(
        "background: %1; border-radius: 10px; padding: 4px;").arg(StyleManager::BACKGROUND));
    auto *statsLayout = new QVBoxLayout(statsContainer);
    statsLayout->setContentsMargins(12, 10, 12, 10);
    statsLayout->setSpacing(6);

    auto makeStatRow = [&](const QString &icon, const QString &label, QLabel **valuePtr){
        auto *row = new QHBoxLayout();
        auto *iconLbl = new QLabel(icon, statsContainer);
        iconLbl->setStyleSheet("font-size: 14px; background: transparent;");
        auto *lblWidget = new QLabel(label, statsContainer);
        lblWidget->setStyleSheet(QString("color: %1; font-size: 11px; background: transparent;")
                                 .arg(StyleManager::TEXT_SECONDARY));
        auto *val = new QLabel("—", statsContainer);
        val->setStyleSheet(QString("color: %1; font-size: 12px; font-weight: 700; background: transparent;")
                           .arg(StyleManager::TEXT_PRIMARY));
        *valuePtr = val;
        row->addWidget(iconLbl);
        row->addWidget(lblWidget);
        row->addStretch();
        row->addWidget(val);
        statsLayout->addLayout(row);
    };

    makeStatRow("👥", "Employees", &m_statTotal);
    makeStatRow("💰", "Payroll",   &m_statPayroll);
    makeStatRow("📈", "Avg Salary",&m_statAvgSalary);
    layout->addWidget(statsContainer);
}

void DashboardWindow::setupCentralWidget()
{
    setupSidebar();

    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    mainLayout->addWidget(m_sidebar);

    // Right side: stacked widget
    m_mainStack = new QStackedWidget(centralWidget);

    // --- Page 0: Employees ---
    m_employeePage = new QWidget(m_mainStack);
    auto *empLayout = new QVBoxLayout(m_employeePage);
    empLayout->setContentsMargins(24, 20, 24, 20);
    empLayout->setSpacing(16);

    // Page header
    auto *pageHeader = new QHBoxLayout();
    auto *pageTitleLabel = new QLabel("👥  Employees", m_employeePage);
    pageTitleLabel->setStyleSheet(QString("color: %1; font-size: 22px; font-weight: 700; background: transparent;")
                                  .arg(StyleManager::TEXT_PRIMARY));
    pageHeader->addWidget(pageTitleLabel);
    pageHeader->addStretch();

    // Notification inline label
    m_notifLabel = new QLabel("", m_employeePage);
    m_notifLabel->setVisible(false);
    m_notifLabel->setStyleSheet("border-radius: 6px; padding: 6px 14px; font-size: 12px; font-weight: 600;");
    pageHeader->addWidget(m_notifLabel);

    auto *addBtn = new QPushButton("➕  Add Employee", m_employeePage);
    addBtn->setStyleSheet(StyleManager::getButtonPrimaryStyle());
    addBtn->setFixedHeight(40);
    addBtn->setCursor(Qt::PointingHandCursor);
    connect(addBtn, &QPushButton::clicked, this, &DashboardWindow::onAddEmployee);
    pageHeader->addWidget(addBtn);

    empLayout->addLayout(pageHeader);

    // Search / filter bar
    m_searchWidget = new SearchFilterWidget(m_employeePage);
    empLayout->addWidget(m_searchWidget);

    // Table
    m_tableView = new QTableView(m_employeePage);
    m_tableView->setModel(m_proxyModel);
    m_tableView->setSortingEnabled(true);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->horizontalHeader()->setStretchLastSection(false);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    m_tableView->horizontalHeader()->setSectionResizeMode(
        EmployeeTableModel::COL_NAME, QHeaderView::Stretch);
    m_tableView->verticalHeader()->setVisible(false);
    m_tableView->setShowGrid(false);
    m_tableView->setFrameShape(QFrame::NoFrame);
    m_tableView->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_tableView->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_tableView->verticalHeader()->setDefaultSectionSize(52);
    m_tableView->setStyleSheet(StyleManager::getTableStyle());

    // Set initial column widths
    m_tableView->setColumnWidth(EmployeeTableModel::COL_ID,          60);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_ROLE,       110);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_DEPARTMENT, 120);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_EMAIL,      200);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_SALARY,     120);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_BONUS,      110);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_TOTAL_COMP, 130);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_STATUS,      90);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_JOINING_DATE,120);
    m_tableView->setColumnWidth(EmployeeTableModel::COL_YEARS,       60);

    empLayout->addWidget(m_tableView);
    m_mainStack->addWidget(m_employeePage);

    // --- Page 1: Reports ---
    m_reportsPage = new ReportsWidget(m_repo, m_mainStack);
    m_mainStack->addWidget(m_reportsPage);

    mainLayout->addWidget(m_mainStack, 1);
    setCentralWidget(centralWidget);
}

void DashboardWindow::setupStatusBar()
{
    statusBar()->setStyleSheet(QString(
        "QStatusBar { background: %1; color: %2; border-top: 1px solid %3; font-size: 12px; }")
        .arg(StyleManager::SURFACE, StyleManager::TEXT_SECONDARY, StyleManager::BORDER));
    statusBar()->showMessage("Ready");
}

void DashboardWindow::setupConnections()
{
    // Repo signals
    connect(m_repo, &EmployeeRepository::dataChanged,    this, &DashboardWindow::onDataChanged);
    connect(m_repo, &EmployeeRepository::errorOccurred,  this, &DashboardWindow::onErrorOccurred);

    // Table signals
    connect(m_tableView, &QTableView::doubleClicked,
            this, &DashboardWindow::onTableDoubleClicked);
    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &DashboardWindow::onTableSelectionChanged);
    connect(m_tableView->horizontalHeader(), &QHeaderView::sortIndicatorChanged,
            this, &DashboardWindow::onSortIndicatorChanged);

    // Search / filter
    connect(m_searchWidget, &SearchFilterWidget::filterChanged,
            this, &DashboardWindow::onFilterChanged);

    // Sidebar nav
    connect(m_navEmployees, &QPushButton::clicked, this, &DashboardWindow::onShowEmployeeTable);
    connect(m_navReports,   &QPushButton::clicked, this, &DashboardWindow::onShowReports);

    // Notification auto-hide timer
    connect(m_notifTimer, &QTimer::timeout, [this](){
        m_notifLabel->setVisible(false);
        m_notifTimer->stop();
    });

    // Initial action states
    updateActionStates();
}

void DashboardWindow::applyStyles()
{
    setStyleSheet(StyleManager::getAppStyleSheet());
}

// ─────────────────────────────────────────────
//  Refresh / filter
// ─────────────────────────────────────────────
void DashboardWindow::refreshTable()
{
    QString query  = m_searchWidget ? m_searchWidget->searchText() : "";
    QString role   = m_searchWidget ? m_searchWidget->selectedRole() : "";
    QString status = m_searchWidget ? m_searchWidget->selectedStatus() : "";
    QString dept   = m_searchWidget ? m_searchWidget->selectedDepartment() : "";

    QVector<Employee*> filtered = m_repo->getAllEmployees();

    if (!query.isEmpty())
        filtered = m_repo->search(query);

    if (!role.isEmpty()) {
        filtered.erase(std::remove_if(filtered.begin(), filtered.end(),
            [&](Employee *e){ return e->getRole() != role; }), filtered.end());
    }
    if (!status.isEmpty()) {
        filtered.erase(std::remove_if(filtered.begin(), filtered.end(),
            [&](Employee *e){ return Employee::statusToString(e->getStatus()) != status; }),
            filtered.end());
    }
    if (!dept.isEmpty()) {
        filtered.erase(std::remove_if(filtered.begin(), filtered.end(),
            [&](Employee *e){ return Employee::departmentToString(e->getDepartment()) != dept; }),
            filtered.end());
    }

    std::sort(filtered.begin(), filtered.end(),
        [](Employee* a, Employee* b)
        {
            return a->getId() < b->getId();   // Ascending order
        });

    m_tableModel->refreshData(filtered);

    m_proxyModel->sort(EmployeeTableModel::COL_ID, Qt::AscendingOrder);
    updateStatusBar();
    updateActionStates();
}

void DashboardWindow::updateStatusBar()
{
    int total    = m_repo->count();
    int showing  = m_tableModel->rowCount();
    double payroll = m_repo->totalPayroll();

    statusBar()->showMessage(
        QString("  Showing %1 of %2 employees  |  Total Payroll: %3  |  Last saved: %4")
            .arg(showing).arg(total)
            .arg(Utilities::formatCurrency(payroll))
            .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));

    // Update sidebar stats
    if (m_statTotal)    m_statTotal->setText(QString::number(total));
    if (m_statPayroll)  m_statPayroll->setText(Utilities::formatCurrency((long long)payroll));
    if (m_statAvgSalary) m_statAvgSalary->setText(Utilities::formatCurrency(m_repo->averageSalary()));
}

void DashboardWindow::updateActionStates()
{
    bool hasSelection = m_tableView &&
                        m_tableView->selectionModel() &&
                        m_tableView->selectionModel()->hasSelection();

    if (m_editAction)   m_editAction->setEnabled(hasSelection);
    if (m_deleteAction) m_deleteAction->setEnabled(hasSelection);
    if (m_viewAction)   m_viewAction->setEnabled(hasSelection);
}

void DashboardWindow::showNotification(const QString &msg, const QString &type)
{
    QString bg, fg;
    if (type == "success") { bg = "rgba(16,185,129,0.15)"; fg = "#10b981"; }
    else if (type == "error") { bg = "rgba(239,68,68,0.15)"; fg = "#ef4444"; }
    else { bg = "rgba(79,70,229,0.15)"; fg = "#818cf8"; }

    m_notifLabel->setText(msg);
    m_notifLabel->setStyleSheet(QString(
        "background: %1; color: %2; border: 1px solid %2; "
        "border-radius: 6px; padding: 6px 14px; font-size: 12px; font-weight: 600;")
        .arg(bg, fg));
    m_notifLabel->setVisible(true);
    m_notifTimer->start(3500);
}

// ─────────────────────────────────────────────
//  Slot implementations
// ─────────────────────────────────────────────
void DashboardWindow::onAddEmployee()
{
    AddEmployeeDialog dlg(this, AddEmployeeDialog::Add);
    if (dlg.exec() == QDialog::Accepted && dlg.isValid()) {
        Employee *emp = dlg.getEmployee();
        if (emp) {
            if (m_repo->addEmployee(emp)) {
                showNotification(QString("✓  %1 added successfully.").arg(emp->getName()), "success");
                m_repo->save();
            }
        }
    }
}

void DashboardWindow::onEditEmployee()
{
    if (!m_tableView->selectionModel()->hasSelection()) return;

    QModelIndex proxyIdx = m_tableView->currentIndex();
    QModelIndex srcIdx   = m_proxyModel->mapToSource(proxyIdx);
    Employee *emp = m_tableModel->getEmployee(srcIdx.row());
    if (!emp) return;

    AddEmployeeDialog dlg(emp, this);
    if (dlg.exec() == QDialog::Accepted && dlg.isValid()) {
        Employee *updated = dlg.getEmployee();
        if (updated) {
            m_repo->updateEmployee(emp->getId(), updated);
            showNotification(QString("✓  %1 updated successfully.").arg(updated->getName()), "success");
            m_repo->save();
        }
    }
}

void DashboardWindow::onDeleteEmployee()
{
    if (!m_tableView->selectionModel()->hasSelection()) return;

    QModelIndex proxyIdx = m_tableView->currentIndex();
    QModelIndex srcIdx   = m_proxyModel->mapToSource(proxyIdx);
    Employee *emp = m_tableModel->getEmployee(srcIdx.row());
    if (!emp) return;

    QMessageBox confirm(this);
    confirm.setWindowTitle("Confirm Delete");
    confirm.setText(QString("Delete <b>%1</b>?").arg(emp->getName()));
    confirm.setInformativeText("This action cannot be undone.");
    confirm.setIcon(QMessageBox::Warning);
    confirm.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
    confirm.setDefaultButton(QMessageBox::Cancel);
    confirm.setStyleSheet(StyleManager::getAppStyleSheet() + StyleManager::getButtonPrimaryStyle());

    if (confirm.exec() == QMessageBox::Yes) {
        QString name = emp->getName();
        m_repo->removeEmployee(emp->getId());
        showNotification(QString("🗑  %1 removed.").arg(name), "error");
        m_repo->save();
    }
}

void DashboardWindow::onViewDetails()
{
    if (!m_tableView->selectionModel()->hasSelection()) return;

    QModelIndex proxyIdx = m_tableView->currentIndex();
    QModelIndex srcIdx   = m_proxyModel->mapToSource(proxyIdx);
    Employee *emp = m_tableModel->getEmployee(srcIdx.row());
    if (!emp) return;

    EmployeeDetailDialog dlg(emp, this);
    connect(&dlg, &EmployeeDetailDialog::editRequested,
            this, [this](int id){
                Employee *e = m_repo->findById(id);
                if (!e) return;
                AddEmployeeDialog editDlg(e, this);
                if (editDlg.exec() == QDialog::Accepted && editDlg.isValid()) {
                    Employee *updated = editDlg.getEmployee();
                    if (updated) {
                        m_repo->updateEmployee(id, updated);
                        m_repo->save();
                        showNotification("✓  Employee updated.", "success");
                    }
                }
            });
    dlg.exec();
}

void DashboardWindow::onSaveData()
{
    if (m_repo->save()) {
        showNotification("💾  Data saved successfully.", "success");
        statusBar()->showMessage("Data saved — " +
            QDateTime::currentDateTime().toString("hh:mm:ss"), 3000);
    } else {
        showNotification("⚠  Failed to save data.", "error");
    }
}

void DashboardWindow::onExportCsv()
{
    QString path = QFileDialog::getSaveFileName(
        this, "Export to CSV", "employees.csv", "CSV Files (*.csv)");
    if (path.isEmpty()) return;

    if (m_repo->exportCsv(path)) {
        showNotification("📤  Exported to CSV successfully.", "success");
    } else {
        showNotification("⚠  Export failed.", "error");
    }
}

void DashboardWindow::onRefreshData()
{
    refreshTable();
    if (m_mainStack->currentWidget() == m_reportsPage)
        m_reportsPage->refresh();
    showNotification("🔄  Data refreshed.", "info");
}

void DashboardWindow::onShowEmployeeTable()
{
    m_mainStack->setCurrentWidget(m_employeePage);
    m_navEmployees->setChecked(true);
    m_navReports->setChecked(false);
}

void DashboardWindow::onShowReports()
{
    m_mainStack->setCurrentWidget(m_reportsPage);
    m_reportsPage->refresh();
    m_navReports->setChecked(true);
    m_navEmployees->setChecked(false);
}

void DashboardWindow::onAbout()
{
    QMessageBox about(this);
    about.setWindowTitle("About EMS Pro");
    about.setStyleSheet(StyleManager::getAppStyleSheet());
    about.setIconPixmap(QPixmap());
    about.setText("<h2 style='color:#818cf8;'>EMS Pro</h2>");
    about.setInformativeText(
        "<b>Employee Management System</b><br>"
        "Built with C++17 &amp; Qt6<br><br>"
        "<b>OOP Concepts Used:</b><br>"
        "• Abstraction – IDisplayable, ISerializable interfaces<br>"
        "• Encapsulation – private/protected members with getters/setters<br>"
        "• Inheritance – Manager, Developer, Designer, Analyst ← Employee<br>"
        "• Dynamic Polymorphism – virtual display(), calculateBonus(), etc.<br>"
        "• Static Polymorphism – overloaded formatCurrency(), formatDate(), truncate()<br>"
        "• File Handling – JSON save/load, CSV export<br>"
        "• Static Members – s_totalEmployees, s_nextId<br>"
        "• Factory Pattern – EmployeeFactory::createFromJson()<br>"
        "• Repository Pattern – EmployeeRepository<br>"
        "• MVC – EmployeeTableModel (QAbstractTableModel)<br>"
        "<br><i>Version 1.0.0</i>"
    );
    about.exec();
}

void DashboardWindow::onTableDoubleClicked(const QModelIndex &index)
{
    Q_UNUSED(index)
    onViewDetails();
}

void DashboardWindow::onTableSelectionChanged()
{
    updateActionStates();
}

void DashboardWindow::onFilterChanged()
{
    refreshTable();
}

void DashboardWindow::onSortIndicatorChanged(int logicalIndex, Qt::SortOrder order)
{
    Q_UNUSED(logicalIndex)
    Q_UNUSED(order)
    // QSortFilterProxyModel handles sorting automatically
}

void DashboardWindow::onDataChanged()
{
    refreshTable();
    updateStatusBar();
}

void DashboardWindow::onErrorOccurred(const QString &message)
{
    showNotification("⚠  " + message, "error");
}

// ─────────────────────────────────────────────
//  Event overrides
// ─────────────────────────────────────────────
void DashboardWindow::closeEvent(QCloseEvent *event)
{
    if (m_repo->isDirty()) {
        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "Unsaved Changes",
            "You have unsaved changes. Save before exiting?",
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

        if (reply == QMessageBox::Cancel) { event->ignore(); return; }
        if (reply == QMessageBox::Save)   { m_repo->save(); }
    }
    event->accept();
}

void DashboardWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
}
