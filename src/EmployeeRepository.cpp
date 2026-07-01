#include "EmployeeRepository.h"
#include "EmployeeFactory.h"
#include "Manager.h"
#include "Developer.h"
#include "Designer.h"
#include "Analyst.h"
#include <algorithm>
#include <QDate>

EmployeeRepository::EmployeeRepository(QObject *parent)
    : QObject(parent), m_isDirty(false)
{
    load();
    if (m_employees.isEmpty()) {
        seedSampleData();
    }
}

EmployeeRepository::~EmployeeRepository()
{
    if (m_isDirty) save();
    qDeleteAll(m_employees);
    m_employees.clear();
}

bool EmployeeRepository::addEmployee(Employee *emp)
{
    if (!emp) return false;
    // Check duplicate ID
    for (auto *e : m_employees)
        if (e->getId() == emp->getId()) {
            emit errorOccurred(QString("Employee ID %1 already exists.").arg(emp->getId()));
            return false;
        }
    m_employees.append(emp);
    m_isDirty = true;
    emit employeeAdded(emp->getId());
    emit dataChanged();
    return true;
}

bool EmployeeRepository::removeEmployee(int id)
{
    for (int i = 0; i < m_employees.size(); ++i) {
        if (m_employees[i]->getId() == id) {
            delete m_employees[i];
            m_employees.removeAt(i);
            m_isDirty = true;
            emit employeeRemoved(id);
            emit dataChanged();
            return true;
        }
    }
    emit errorOccurred(QString("Employee ID %1 not found.").arg(id));
    return false;
}

bool EmployeeRepository::updateEmployee(int id, Employee *updated)
{
    for (int i = 0; i < m_employees.size(); ++i) {
        if (m_employees[i]->getId() == id) {
            delete m_employees[i];
            m_employees[i] = updated;
            m_isDirty = true;
            emit employeeUpdated(id);
            emit dataChanged();
            return true;
        }
    }
    return false;
}

Employee* EmployeeRepository::findById(int id) const
{
    for (auto *e : m_employees)
        if (e->getId() == id) return e;
    return nullptr;
}

Employee* EmployeeRepository::findByName(const QString &name) const
{
    for (auto *e : m_employees)
        if (e->getName().compare(name, Qt::CaseInsensitive) == 0) return e;
    return nullptr;
}

QVector<Employee*> EmployeeRepository::getAllEmployees() const { return m_employees; }

QVector<Employee*> EmployeeRepository::getByRole(const QString &role) const
{
    return filter([&](Employee *e){ return e->getRole() == role; });
}

QVector<Employee*> EmployeeRepository::getByDepartment(Department dept) const
{
    return filter([&](Employee *e){ return e->getDepartment() == dept; });
}

QVector<Employee*> EmployeeRepository::getByStatus(EmployeeStatus status) const
{
    return filter([&](Employee *e){ return e->getStatus() == status; });
}

QVector<Employee*> EmployeeRepository::search(const QString &query) const
{
    QString q = query.toLower();
    return filter([&](Employee *e){
        return e->getName().toLower().contains(q) ||
               e->getEmail().toLower().contains(q) ||
               e->getRole().toLower().contains(q) ||
               QString::number(e->getId()).contains(q) ||
               Employee::departmentToString(e->getDepartment()).toLower().contains(q);
    });
}

QVector<Employee*> EmployeeRepository::filter(std::function<bool(Employee*)> predicate) const
{
    QVector<Employee*> result;
    for (auto *e : m_employees)
        if (predicate(e)) result.append(e);
    return result;
}

void EmployeeRepository::sortBy(const QString &field, Qt::SortOrder order)
{
    auto cmp = [&](Employee *a, Employee *b) -> bool {
        bool asc = (order == Qt::AscendingOrder);
        if (field == "name")
            return asc ? a->getName() < b->getName() : a->getName() > b->getName();
        if (field == "salary")
            return asc ? a->getBaseSalary() < b->getBaseSalary() : a->getBaseSalary() > b->getBaseSalary();
        if (field == "role")
            return asc ? a->getRole() < b->getRole() : a->getRole() > b->getRole();
        if (field == "id")
            return asc ? a->getId() < b->getId() : a->getId() > b->getId();
        return a->getId() < b->getId();
    };
    std::sort(m_employees.begin(), m_employees.end(), cmp);
    emit dataChanged();
}

int    EmployeeRepository::count() const            { return m_employees.size(); }
int    EmployeeRepository::countByRole(const QString &role) const { return getByRole(role).size(); }
bool   EmployeeRepository::isDirty() const          { return m_isDirty; }

double EmployeeRepository::averageSalary() const
{
    if (m_employees.isEmpty()) return 0.0;
    double sum = 0.0;
    for (auto *e : m_employees) sum += e->getBaseSalary();
    return sum / m_employees.size();
}

double EmployeeRepository::totalPayroll() const
{
    double sum = 0.0;
    for (auto *e : m_employees) sum += e->calculateTotalCompensation();
    return sum;
}

double EmployeeRepository::maxSalary() const
{
    if (m_employees.isEmpty()) return 0.0;
    double mx = m_employees[0]->getBaseSalary();
    for (auto *e : m_employees) mx = qMax(mx, e->getBaseSalary());
    return mx;
}

double EmployeeRepository::minSalary() const
{
    if (m_employees.isEmpty()) return 0.0;
    double mn = m_employees[0]->getBaseSalary();
    for (auto *e : m_employees) mn = qMin(mn, e->getBaseSalary());
    return mn;
}

bool EmployeeRepository::load()
{
    QJsonArray arr = m_fileHandler.loadFromJson();
    if (arr.isEmpty()) return false;

    qDeleteAll(m_employees);
    m_employees.clear();

    for (const auto &v : arr) {
        Employee *emp = EmployeeFactory::createFromJson(v.toObject());
        if (emp) m_employees.append(emp);
    }

    // Sort employees by ID in ascending order
    std::sort(m_employees.begin(), m_employees.end(),
        [](Employee *a, Employee *b)
        {
            return a->getId() < b->getId();
        });

    m_isDirty = false;
    return true;
}

bool EmployeeRepository::save()
{
    bool ok = m_fileHandler.saveToJson(m_employees);
    if (ok) m_isDirty = false;
    return ok;
}

bool EmployeeRepository::exportCsv(const QString &path)
{
    return m_fileHandler.exportToCsv(m_employees, path);
}

void EmployeeRepository::seedSampleData()
{
    // Developers
    auto *d1 = new Developer(Employee::generateNextId(), "Alice Johnson",
        "alice@company.com", "+1-555-0101", 95000.0,
        QDate(2021, 3, 15), {"C++", "Python", "Qt"}, "Backend", 3);
    auto *d2 = new Developer(Employee::generateNextId(), "Bob Martinez",
        "bob@company.com", "+1-555-0102", 82000.0,
        QDate(2022, 7, 1), {"JavaScript", "React", "TypeScript"}, "Frontend", 2);
    auto *d3 = new Developer(Employee::generateNextId(), "Carol White",
        "carol@company.com", "+1-555-0103", 110000.0,
        QDate(2019, 11, 20), {"Python", "Go", "Rust", "C++"}, "Full-Stack", 4);

    // Managers
    auto *m1 = new Manager(Employee::generateNextId(), "David Kim",
        "david@company.com", "+1-555-0201", 130000.0,
        QDate(2018, 1, 10), 8, "Senior");
    auto *m2 = new Manager(Employee::generateNextId(), "Emma Davis",
        "emma@company.com", "+1-555-0202", 155000.0,
        QDate(2016, 5, 22), 15, "Director");

    // Designers
    auto *ds1 = new Designer(Employee::generateNextId(), "Frank Lee",
        "frank@company.com", "+1-555-0301", 78000.0,
        QDate(2022, 2, 14), "UI/UX", {"Figma", "Sketch", "Adobe XD"}, false);
    auto *ds2 = new Designer(Employee::generateNextId(), "Grace Patel",
        "grace@company.com", "+1-555-0302", 72000.0,
        QDate(2023, 4, 3), "Graphic", {"Photoshop", "Illustrator", "Figma"}, true);
    ds2->setStatus(EmployeeStatus::OnLeave);

    // Analysts
    auto *a1 = new Analyst(Employee::generateNextId(), "Henry Brown",
        "henry@company.com", "+1-555-0401", 88000.0,
        QDate(2020, 9, 1), "Data", "Expert");
    a1->addCertification("Google Data Analytics");
    a1->addCertification("AWS Cloud Practitioner");
    a1->setReportsGenerated(47);

    auto *a2 = new Analyst(Employee::generateNextId(), "Isabella Chen",
        "isabella@company.com", "+1-555-0402", 76000.0,
        QDate(2021, 6, 15), "Business", "Mid");

    for (Employee *emp : {
         static_cast<Employee*>(d1),
         static_cast<Employee*>(d2),
         static_cast<Employee*>(d3),
         static_cast<Employee*>(m1),
         static_cast<Employee*>(m2),
         static_cast<Employee*>(ds1),
         static_cast<Employee*>(ds2),
         static_cast<Employee*>(a1),
         static_cast<Employee*>(a2)
     })
    {
        m_employees.append(emp);
    }

    m_isDirty = true;
    save();
    emit dataChanged();
}
