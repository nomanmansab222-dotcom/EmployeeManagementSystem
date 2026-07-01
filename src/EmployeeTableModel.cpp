#include "EmployeeTableModel.h"
#include "Utilities.h"
#include "StyleManager.h"
#include <QFont>
#include <QColor>
#include <QBrush>

EmployeeTableModel::EmployeeTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_headers = {
        "ID", "Name", "Role", "Department", "Email",
        "Base Salary", "Bonus", "Total Comp.", "Status",
        "Joined", "Years"
    };
}

int EmployeeTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return m_employees.size();
}

int EmployeeTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return COLUMN_COUNT;
}

QVariant EmployeeTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_employees.size())
        return QVariant();

    Employee *emp = m_employees.at(index.row());
    int col = index.column();

    if (role == Qt::DisplayRole) {
        switch (col) {
            case COL_ID:         return QString("#%1").arg(emp->getId());
            case COL_NAME:       return emp->getName();
            case COL_ROLE:       return emp->getRole();
            case COL_DEPARTMENT: return Employee::departmentToString(emp->getDepartment());
            case COL_EMAIL:      return emp->getEmail();
            case COL_SALARY:     return Utilities::formatCurrency(emp->getBaseSalary());
            case COL_BONUS:      return Utilities::formatCurrency(emp->calculateBonus());
            case COL_TOTAL_COMP: return Utilities::formatCurrency(emp->calculateTotalCompensation());
            case COL_STATUS:     return Employee::statusToString(emp->getStatus());
            case COL_JOINING_DATE: return Utilities::formatDate(emp->getJoiningDate());
            case COL_YEARS:      return QString("%1 yr%2").arg(emp->getYearsOfService())
                                                          .arg(emp->getYearsOfService() == 1 ? "" : "s");
            default: return QVariant();
        }
    }

    if (role == Qt::ForegroundRole) {
        switch (col) {
            case COL_ROLE: {
                QString color = StyleManager::getRoleColor(emp->getRole());
                return QBrush(QColor(color));
            }
            case COL_STATUS: {
                QString color = StyleManager::getStatusColor(
                    Employee::statusToString(emp->getStatus()));
                return QBrush(QColor(color));
            }
            case COL_SALARY:
            case COL_BONUS:
            case COL_TOTAL_COMP:
                return QBrush(QColor("#a3e635"));
            case COL_ID:
                return QBrush(QColor("#94a3b8"));
            default:
                return QBrush(QColor("#f1f5f9"));
        }
    }

    if (role == Qt::FontRole) {
        QFont font;
        if (col == COL_NAME)       { font.setBold(true); font.setPointSize(13); return font; }
        if (col == COL_TOTAL_COMP) { font.setBold(true); return font; }
        if (col == COL_ROLE)       { font.setBold(true); return font; }
        return QVariant();
    }

    if (role == Qt::TextAlignmentRole) {
        switch (col) {
            case COL_SALARY:
            case COL_BONUS:
            case COL_TOTAL_COMP:
                return int(Qt::AlignRight | Qt::AlignVCenter);
            case COL_ID:
            case COL_YEARS:
                return int(Qt::AlignCenter);
            default:
                return int(Qt::AlignLeft | Qt::AlignVCenter);
        }
    }

    if (role == Qt::UserRole) {
        // Return employee id for identification
        return emp->getId();
    }

    return QVariant();
}

QVariant EmployeeTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole && section < m_headers.size())
        return m_headers.at(section);
    return QVariant();
}

Qt::ItemFlags EmployeeTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

void EmployeeTableModel::setEmployees(const QVector<Employee*> &employees)
{
    beginResetModel();
    m_employees = employees;
    endResetModel();
}

void EmployeeTableModel::refreshData(const QVector<Employee*> &employees)
{
    setEmployees(employees);
}

Employee* EmployeeTableModel::getEmployee(int row) const
{
    if (row < 0 || row >= m_employees.size()) return nullptr;
    return m_employees.at(row);
}

int EmployeeTableModel::findRow(int employeeId) const
{
    for (int i = 0; i < m_employees.size(); ++i)
        if (m_employees[i]->getId() == employeeId) return i;
    return -1;
}
