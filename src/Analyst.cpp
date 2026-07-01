#include "Analyst.h"
#include <QJsonArray>

Analyst::Analyst()
    : Employee(), m_analyticsField("Data"), m_reportsGenerated(0), m_expertiseLevel("Mid")
{
    m_department = Department::Analytics;
}

Analyst::Analyst(int id, const QString &name, const QString &email,
                 const QString &phone, double baseSalary,
                 const QDate &joiningDate, const QString &field,
                 const QString &expertise)
    : Employee(id, name, email, phone, baseSalary, joiningDate, Department::Analytics),
      m_analyticsField(field), m_reportsGenerated(0), m_expertiseLevel(expertise)
{}

QString Analyst::getRole() const { return "Analyst"; }

double Analyst::calculateBonus() const
{
    double expertiseBonus = 0.0;
    if (m_expertiseLevel == "Expert")     expertiseBonus = m_baseSalary * 0.12;
    else if (m_expertiseLevel == "Mid")   expertiseBonus = m_baseSalary * 0.07;
    else                                  expertiseBonus = m_baseSalary * 0.04;

    double certBonus    = m_certifications.size() * 600.0;
    double reportBonus  = m_reportsGenerated * 50.0;
    return expertiseBonus + certBonus + reportBonus;
}

double Analyst::calculateTotalCompensation() const
{
    return m_baseSalary + calculateBonus();
}

QString Analyst::getRoleSpecificInfo() const
{
    return QString("Field: %1 | Expertise: %2 | Certs: %3 | Reports: %4")
        .arg(m_analyticsField)
        .arg(m_expertiseLevel)
        .arg(m_certifications.join(", "))
        .arg(m_reportsGenerated);
}

void Analyst::display() const
{
    Employee::display();
    qDebug() << "  Field:" << m_analyticsField
             << "| Expertise:" << m_expertiseLevel
             << "| Certs:" << m_certifications.size();
}

QString Analyst::getSummary() const
{
    return Employee::getSummary() +
           QString(" | %1 | %2").arg(m_analyticsField).arg(m_expertiseLevel);
}

QJsonObject Analyst::toJson() const
{
    QJsonObject obj = Employee::toJson();
    obj["analyticsField"]    = m_analyticsField;
    obj["expertiseLevel"]    = m_expertiseLevel;
    obj["reportsGenerated"]  = m_reportsGenerated;
    QJsonArray certs;
    for (const auto &c : m_certifications) certs.append(c);
    obj["certifications"] = certs;
    return obj;
}

void Analyst::fromJson(const QJsonObject &json)
{
    Employee::fromJson(json);
    m_analyticsField   = json["analyticsField"].toString("Data");
    m_expertiseLevel   = json["expertiseLevel"].toString("Mid");
    m_reportsGenerated = json["reportsGenerated"].toInt(0);
    m_certifications.clear();
    for (const auto &v : json["certifications"].toArray())
        m_certifications.append(v.toString());
}

QString     Analyst::getAnalyticsField() const   { return m_analyticsField; }
QStringList Analyst::getCertifications() const   { return m_certifications; }
int         Analyst::getReportsGenerated() const { return m_reportsGenerated; }
QString     Analyst::getExpertiseLevel() const   { return m_expertiseLevel; }

void Analyst::setAnalyticsField(const QString &f)      { m_analyticsField = f; }
void Analyst::setCertifications(const QStringList &c)  { m_certifications = c; }
void Analyst::setReportsGenerated(int c)               { m_reportsGenerated = c; }
void Analyst::setExpertiseLevel(const QString &l)      { m_expertiseLevel = l; }

void Analyst::addCertification(const QString &cert)
{
    if (!m_certifications.contains(cert))
        m_certifications.append(cert);
}
