#include "Employee.h"
#include <QDebug>
#include <QDate>

// Static members initialization
int Employee::s_totalEmployees = 0;
int Employee::s_nextId = 1;

Employee::Employee()
    : m_id(0), m_name("Unknown"), m_email(""), m_phone(""),
      m_baseSalary(0.0), m_joiningDate(QDate::currentDate()),
      m_status(EmployeeStatus::Active), m_department(Department::Engineering)
{
    ++s_totalEmployees;
}

Employee::Employee(int id, const QString &name, const QString &email,
                   const QString &phone, double baseSalary,
                   const QDate &joiningDate, Department dept)
    : m_id(id), m_name(name), m_email(email), m_phone(phone),
      m_baseSalary(baseSalary), m_joiningDate(joiningDate),
      m_status(EmployeeStatus::Active), m_department(dept)
{
    ++s_totalEmployees;
    if (id >= s_nextId) s_nextId = id + 1;
}

Employee::~Employee()
{
    --s_totalEmployees;
}

// --- Virtual methods with default implementations ---

void Employee::display() const
{
    qDebug() << "Employee:" << m_name << "| Role:" << getRole()
             << "| ID:" << m_id << "| Salary:" << m_baseSalary;
}

QString Employee::getDisplayName() const
{
    return QString("[%1] %2 (%3)").arg(m_id).arg(m_name).arg(getRole());
}

QString Employee::getSummary() const
{
    return QString("%1 | %2 | %3 | %4")
        .arg(m_name)
        .arg(getRole())
        .arg(departmentToString(m_department))
        .arg(QString::number(m_baseSalary, 'f', 2));
}

// --- Serialization ---

QJsonObject Employee::toJson() const
{
    QJsonObject obj;
    obj["id"]           = m_id;
    obj["name"]         = m_name;
    obj["email"]        = m_email;
    obj["phone"]        = m_phone;
    obj["baseSalary"]   = m_baseSalary;
    obj["joiningDate"]  = m_joiningDate.toString(Qt::ISODate);
    obj["status"]       = statusToString(m_status);
    obj["department"]   = departmentToString(m_department);
    obj["role"]         = getRole();
    return obj;
}

void Employee::fromJson(const QJsonObject &json)
{
    m_id          = json["id"].toInt();
    m_name        = json["name"].toString();
    m_email       = json["email"].toString();
    m_phone       = json["phone"].toString();
    m_baseSalary  = json["baseSalary"].toDouble();
    m_joiningDate = QDate::fromString(json["joiningDate"].toString(), Qt::ISODate);
    m_status      = stringToStatus(json["status"].toString());
    m_department  = stringToDepartment(json["department"].toString());
    if (m_id >= s_nextId) s_nextId = m_id + 1;
}

QString Employee::serialize() const
{
    return QString("%1,%2,%3,%4,%5,%6,%7,%8")
        .arg(m_id).arg(m_name).arg(getRole())
        .arg(departmentToString(m_department))
        .arg(m_email).arg(m_phone)
        .arg(m_baseSalary).arg(m_joiningDate.toString(Qt::ISODate));
}

// --- Getters ---

int Employee::getId() const               { return m_id; }
QString Employee::getName() const         { return m_name; }
QString Employee::getEmail() const        { return m_email; }
QString Employee::getPhone() const        { return m_phone; }
double  Employee::getBaseSalary() const   { return m_baseSalary; }
QDate   Employee::getJoiningDate() const  { return m_joiningDate; }
EmployeeStatus Employee::getStatus() const { return m_status; }
Department Employee::getDepartment() const { return m_department; }

int Employee::getYearsOfService() const
{
    return m_joiningDate.daysTo(QDate::currentDate()) / 365;
}

// --- Setters ---

void Employee::setName(const QString &name)       { m_name = name; }
void Employee::setEmail(const QString &email)     { m_email = email; }
void Employee::setPhone(const QString &phone)     { m_phone = phone; }
void Employee::setSalary(double salary)     { m_baseSalary = salary; }
void Employee::setBaseSalary(double salary) { m_baseSalary = salary; }
void Employee::setStatus(EmployeeStatus status)   { m_status = status; }
void Employee::setDepartment(Department dept)     { m_department = dept; }

// --- Static methods ---

int Employee::getTotalEmployees()  { return s_totalEmployees; }
int Employee::generateNextId()     { return s_nextId++; }
void Employee::resetIdCounter(int val) { s_nextId = val; }

// --- Static conversion utilities ---

QString Employee::statusToString(EmployeeStatus status)
{
    switch (status) {
        case EmployeeStatus::Active:     return "Active";
        case EmployeeStatus::OnLeave:    return "On Leave";
        case EmployeeStatus::Terminated: return "Terminated";
    }
    return "Active";
}

EmployeeStatus Employee::stringToStatus(const QString &str)
{
    if (str == "On Leave")    return EmployeeStatus::OnLeave;
    if (str == "Terminated")  return EmployeeStatus::Terminated;
    return EmployeeStatus::Active;
}

QString Employee::departmentToString(Department dept)
{
    switch (dept) {
        case Department::Engineering: return "Engineering";
        case Department::Management:  return "Management";
        case Department::Design:      return "Design";
        case Department::Analytics:   return "Analytics";
        case Department::HR:          return "HR";
        case Department::Finance:     return "Finance";
    }
    return "Engineering";
}

Department Employee::stringToDepartment(const QString &str)
{
    if (str == "Management")  return Department::Management;
    if (str == "Design")      return Department::Design;
    if (str == "Analytics")   return Department::Analytics;
    if (str == "HR")          return Department::HR;
    if (str == "Finance")     return Department::Finance;
    return Department::Engineering;
}
