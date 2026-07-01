#include "SearchFilterWidget.h"
#include "StyleManager.h"
#include <QLabel>

SearchFilterWidget::SearchFilterWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    connectSignals();
}

void SearchFilterWidget::setupUi()
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    // Search icon + input
    auto *searchIcon = new QLabel("🔍", this);
    searchIcon->setStyleSheet("font-size: 16px; background: transparent; color: #94a3b8;");

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search by name, email, role, ID...");
    m_searchEdit->setClearButtonEnabled(true);
    m_searchEdit->setMinimumWidth(240);

    // Role filter
    m_roleFilter = new QComboBox(this);
    m_roleFilter->addItem("All Roles", "");
    m_roleFilter->addItem("Developer", "Developer");
    m_roleFilter->addItem("Manager", "Manager");
    m_roleFilter->addItem("Designer", "Designer");
    m_roleFilter->addItem("Analyst", "Analyst");
    m_roleFilter->setFixedWidth(130);

    // Status filter
    m_statusFilter = new QComboBox(this);
    m_statusFilter->addItem("All Status", "");
    m_statusFilter->addItem("Active", "Active");
    m_statusFilter->addItem("On Leave", "On Leave");
    m_statusFilter->addItem("Terminated", "Terminated");
    m_statusFilter->setFixedWidth(130);

    // Department filter
    m_deptFilter = new QComboBox(this);
    m_deptFilter->addItem("All Depts", "");
    m_deptFilter->addItem("Engineering", "Engineering");
    m_deptFilter->addItem("Management", "Management");
    m_deptFilter->addItem("Design", "Design");
    m_deptFilter->addItem("Analytics", "Analytics");
    m_deptFilter->addItem("HR", "HR");
    m_deptFilter->addItem("Finance", "Finance");
    m_deptFilter->setFixedWidth(130);

    // Clear button
    m_clearBtn = new QPushButton("✕ Clear", this);
    m_clearBtn->setFixedWidth(80);
    m_clearBtn->setCursor(Qt::PointingHandCursor);
    m_clearBtn->setStyleSheet(StyleManager::getButtonSecondaryStyle());

    layout->addWidget(searchIcon);
    layout->addWidget(m_searchEdit, 1);
    layout->addWidget(m_roleFilter);
    layout->addWidget(m_statusFilter);
    layout->addWidget(m_deptFilter);
    layout->addWidget(m_clearBtn);

    // Apply input style
    QString inputStyle = StyleManager::getInputStyle();
    m_searchEdit->setStyleSheet(inputStyle);
    m_roleFilter->setStyleSheet(inputStyle);
    m_statusFilter->setStyleSheet(inputStyle);
    m_deptFilter->setStyleSheet(inputStyle);
}

void SearchFilterWidget::connectSignals()
{
    connect(m_searchEdit, &QLineEdit::textChanged, this, &SearchFilterWidget::filterChanged);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &SearchFilterWidget::searchTextChanged);
    connect(m_roleFilter,   QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SearchFilterWidget::filterChanged);
    connect(m_statusFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SearchFilterWidget::filterChanged);
    connect(m_deptFilter,   QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SearchFilterWidget::filterChanged);
    connect(m_clearBtn, &QPushButton::clicked, this, &SearchFilterWidget::clearFilters);
    connect(m_clearBtn, &QPushButton::clicked, this, &SearchFilterWidget::clearRequested);
}

QString SearchFilterWidget::searchText() const      { return m_searchEdit->text(); }
QString SearchFilterWidget::selectedRole() const    { return m_roleFilter->currentData().toString(); }
QString SearchFilterWidget::selectedStatus() const  { return m_statusFilter->currentData().toString(); }
QString SearchFilterWidget::selectedDepartment() const { return m_deptFilter->currentData().toString(); }

void SearchFilterWidget::clearFilters()
{
    m_searchEdit->clear();
    m_roleFilter->setCurrentIndex(0);
    m_statusFilter->setCurrentIndex(0);
    m_deptFilter->setCurrentIndex(0);
    emit filterChanged();
}
