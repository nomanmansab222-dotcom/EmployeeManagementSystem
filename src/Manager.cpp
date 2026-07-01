#include "Manager.h"
#include <QJsonArray>

Manager::Manager()
    : Employee(), m_teamSize(0), m_managementBonus(5000.0), m_managerLevel("Senior")
{}

Manager::Manager(int id, const QString &name, const QString &email,
                 const QString &phone, double baseSalary,
                 const QDate &joiningDate, int teamSize, const QString &level)
    : Employee(id, name, email, phone, baseSalary, joiningDate, Department::Management),
      m_teamSize(teamSize), m_managementBonus(5000.0), m_managerLevel(level)
{}

// --- Dynamic Polymorphism overrides ---

QString Manager::getRole() const
{
    return "Manager";
}

double Manager::calculateBonus() const
{
    // Bonus = management bonus + 10% of base salary per year of service (capped at 5 years)
    int years = getYearsOfService();
    double perfBonus = m_baseSalary * 0.10 * qMin(years, 5);
    double teamBonus = m_teamSize * 200.0; // 200 per team member
    return m_managementBonus + perfBonus + teamBonus;
}

double Manager::calculateTotalCompensation() const
{
    return m_baseSalary + calculateBonus();
}

QString Manager::getRoleSpecificInfo() const
{
    return QString("Level: %1 | Team Size: %2 | Mgmt Bonus: $%3")
        .arg(m_managerLevel)
        .arg(m_teamSize)
        .arg(QString::number(m_managementBonus, 'f', 2));
}

void Manager::display() const
{
    Employee::display();
    qDebug() << "  Manager Level:" << m_managerLevel
             << "| Team Size:" << m_teamSize;
}

QString Manager::getSummary() const
{
    return Employee::getSummary() +
           QString(" | Team: %1 | Level: %2").arg(m_teamSize).arg(m_managerLevel);
}

// --- Serialization ---

QJsonObject Manager::toJson() const
{
    QJsonObject obj = Employee::toJson();
    obj["teamSize"]        = m_teamSize;
    obj["managementBonus"] = m_managementBonus;
    obj["managerLevel"]    = m_managerLevel;
    QJsonArray members;
    for (const auto &id : m_teamMemberIds) members.append(id);
    obj["teamMemberIds"] = members;
    return obj;
}

void Manager::fromJson(const QJsonObject &json)
{
    Employee::fromJson(json);
    m_teamSize        = json["teamSize"].toInt(5);
    m_managementBonus = json["managementBonus"].toDouble(5000.0);
    m_managerLevel    = json["managerLevel"].toString("Senior");
    m_teamMemberIds.clear();
    for (const auto &v : json["teamMemberIds"].toArray())
        m_teamMemberIds.append(v.toString());
}

// --- Manager-specific ---

int     Manager::getTeamSize() const      { return m_teamSize; }
QString Manager::getManagerLevel() const  { return m_managerLevel; }
double  Manager::getManagementBonus() const { return m_managementBonus; }
QStringList Manager::getTeamMemberIds() const { return m_teamMemberIds; }

void Manager::setTeamSize(int size)               { m_teamSize = size; }
void Manager::setManagerLevel(const QString &l)   { m_managerLevel = l; }
void Manager::setManagementBonus(double bonus)    { m_managementBonus = bonus; }

void Manager::addTeamMember(const QString &memberId)
{
    if (!m_teamMemberIds.contains(memberId))
        m_teamMemberIds.append(memberId);
}
