#include "Developer.h"
#include <QJsonArray>

Developer::Developer()
    : Employee(), m_specialization("Backend"), m_experienceLevel(2), m_projectsCompleted(0)
{
    m_programmingLanguages << "C++";
}

Developer::Developer(int id, const QString &name, const QString &email,
                     const QString &phone, double baseSalary,
                     const QDate &joiningDate, const QStringList &languages,
                     const QString &specialization, int expLevel)
    : Employee(id, name, email, phone, baseSalary, joiningDate, Department::Engineering),
      m_programmingLanguages(languages), m_specialization(specialization),
      m_experienceLevel(expLevel), m_projectsCompleted(0)
{}

// --- Dynamic Polymorphism overrides ---

QString Developer::getRole() const
{
    return "Developer";
}

double Developer::calculateBonus() const
{
    // Bonus = experience multiplier * projects * base factor
    double expMultiplier = 0.0;
    switch (m_experienceLevel) {
        case 1: expMultiplier = 0.05; break; // Junior
        case 2: expMultiplier = 0.10; break; // Mid
        case 3: expMultiplier = 0.15; break; // Senior
        case 4: expMultiplier = 0.20; break; // Lead
    }
    double langBonus = m_programmingLanguages.size() * 500.0;
    double projectBonus = m_projectsCompleted * 100.0;
    return (m_baseSalary * expMultiplier) + langBonus + projectBonus;
}

double Developer::calculateTotalCompensation() const
{
    return m_baseSalary + calculateBonus();
}

QString Developer::getRoleSpecificInfo() const
{
    return QString("Level: %1 | Spec: %2 | Languages: %3")
        .arg(getExperienceLevelString())
        .arg(m_specialization)
        .arg(m_programmingLanguages.join(", "));
}

void Developer::display() const
{
    Employee::display();
    qDebug() << "  Specialization:" << m_specialization
             << "| Languages:" << m_programmingLanguages.join(", ")
             << "| Level:" << getExperienceLevelString();
}

QString Developer::getSummary() const
{
    return Employee::getSummary() +
           QString(" | %1 | %2").arg(m_specialization).arg(getExperienceLevelString());
}

// --- Serialization ---

QJsonObject Developer::toJson() const
{
    QJsonObject obj = Employee::toJson();
    QJsonArray langs;
    for (const auto &l : m_programmingLanguages) langs.append(l);
    obj["programmingLanguages"] = langs;
    obj["specialization"]       = m_specialization;
    obj["experienceLevel"]      = m_experienceLevel;
    obj["projectsCompleted"]    = m_projectsCompleted;
    return obj;
}

void Developer::fromJson(const QJsonObject &json)
{
    Employee::fromJson(json);
    m_programmingLanguages.clear();
    for (const auto &v : json["programmingLanguages"].toArray())
        m_programmingLanguages.append(v.toString());
    m_specialization    = json["specialization"].toString("Backend");
    m_experienceLevel   = json["experienceLevel"].toInt(2);
    m_projectsCompleted = json["projectsCompleted"].toInt(0);
}

// --- Developer-specific ---

QStringList Developer::getProgrammingLanguages() const { return m_programmingLanguages; }
QString     Developer::getSpecialization() const       { return m_specialization; }
int         Developer::getExperienceLevel() const      { return m_experienceLevel; }
int         Developer::getProjectsCompleted() const    { return m_projectsCompleted; }

QString Developer::getExperienceLevelString() const
{
    switch (m_experienceLevel) {
        case 1: return "Junior";
        case 2: return "Mid-Level";
        case 3: return "Senior";
        case 4: return "Lead";
    }
    return "Mid-Level";
}

void Developer::setProgrammingLanguages(const QStringList &langs) { m_programmingLanguages = langs; }
void Developer::setSpecialization(const QString &spec)            { m_specialization = spec; }
void Developer::setExperienceLevel(int level)                     { m_experienceLevel = level; }
void Developer::setProjectsCompleted(int count)                   { m_projectsCompleted = count; }

void Developer::addProgrammingLanguage(const QString &lang)
{
    if (!m_programmingLanguages.contains(lang))
        m_programmingLanguages.append(lang);
}
