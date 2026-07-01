#pragma once
#ifndef SEARCHFILTERWIDGET_H
#define SEARCHFILTERWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>

// Search and filter widget for the employee table
class SearchFilterWidget : public QWidget {
    Q_OBJECT

public:
    explicit SearchFilterWidget(QWidget *parent = nullptr);

    QString searchText() const;
    QString selectedRole() const;
    QString selectedStatus() const;
    QString selectedDepartment() const;

signals:
    void filterChanged();
    void searchTextChanged(const QString &text);
    void clearRequested();

public slots:
    void clearFilters();

private:
    void setupUi();
    void connectSignals();

    QLineEdit  *m_searchEdit;
    QComboBox  *m_roleFilter;
    QComboBox  *m_statusFilter;
    QComboBox  *m_deptFilter;
    QPushButton *m_clearBtn;
};

#endif // SEARCHFILTERWIDGET_H
