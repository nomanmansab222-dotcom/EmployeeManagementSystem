#include "Designer.h"
#include <QJsonArray>

Designer::Designer()
    : Employee(), m_designSpecialty("UI/UX"), m_portfolioCount(0), m_isRemote(false)
{
    m_department = Department::Design;
}

Designer::Designer(int id, const QString &name, const QString &email,
                   const QString &phone, double baseSalary,
                   const QDate &joiningDate, const QString &specialty,
                   const QStringList &tools, bool isRemote)
    : Employee(id, name, email, phone, baseSalary, joiningDate, Department::Design),
      m_designSpecialty(specialty), m_tools(tools),
      m_portfolioCount(0), m_isRemote(isRemote)
{}

QString Designer::getRole() const { return "Designer"; }

double Designer::calculateBonus() const
{
    double portfolioBonus = m_portfolioCount * 300.0;
    double toolBonus      = m_tools.size() * 400.0;
    double remoteBonus    = m_isRemote ? 1500.0 : 0.0;
    return (m_baseSalary * 0.08) + portfolioBonus + toolBonus + remoteBonus;
}

double Designer::calculateTotalCompensation() const
{
    return m_baseSalary + calculateBonus();
}

QString Designer::getRoleSpecificInfo() const
{
    return QString("Specialty: %1 | Tools: %2 | Portfolio: %3 | Remote: %4")
        .arg(m_designSpecialty)
        .arg(m_tools.join(", "))
        .arg(m_portfolioCount)
        .arg(m_isRemote ? "Yes" : "No");
}

void Designer::display() const
{
    Employee::display();
    qDebug() << "  Design Specialty:" << m_designSpecialty
             << "| Tools:" << m_tools.join(", ")
             << "| Remote:" << (m_isRemote ? "Yes" : "No");
}

QString Designer::getSummary() const
{
    return Employee::getSummary() +
           QString(" | %1 | %2").arg(m_designSpecialty)
                                .arg(m_isRemote ? "Remote" : "On-site");
}

QJsonObject Designer::toJson() const
{
    QJsonObject obj = Employee::toJson();
    obj["designSpecialty"] = m_designSpecialty;
    QJsonArray tools;
    for (const auto &t : m_tools) tools.append(t);
    obj["tools"]          = tools;
    obj["portfolioCount"] = m_portfolioCount;
    obj["isRemote"]       = m_isRemote;
    return obj;
}

void Designer::fromJson(const QJsonObject &json)
{
    Employee::fromJson(json);
    m_designSpecialty = json["designSpecialty"].toString("UI/UX");
    m_tools.clear();
    for (const auto &v : json["tools"].toArray())
        m_tools.append(v.toString());
    m_portfolioCount = json["portfolioCount"].toInt(0);
    m_isRemote       = json["isRemote"].toBool(false);
}

QString     Designer::getDesignSpecialty() const { return m_designSpecialty; }
QStringList Designer::getTools() const           { return m_tools; }
int         Designer::getPortfolioCount() const  { return m_portfolioCount; }
bool        Designer::getIsRemote() const        { return m_isRemote; }

void Designer::setDesignSpecialty(const QString &s) { m_designSpecialty = s; }
void Designer::setTools(const QStringList &t)        { m_tools = t; }
void Designer::setPortfolioCount(int c)              { m_portfolioCount = c; }
void Designer::setIsRemote(bool r)                   { m_isRemote = r; }
