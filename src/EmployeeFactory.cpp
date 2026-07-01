#include "EmployeeFactory.h"
#include "Manager.h"
#include "Developer.h"
#include "Designer.h"
#include "Analyst.h"

Employee* EmployeeFactory::create(const QString &role)
{
    if (role == "Manager")   return new Manager();
    if (role == "Developer") return new Developer();
    if (role == "Designer")  return new Designer();
    if (role == "Analyst")   return new Analyst();
    return nullptr;
}

Employee* EmployeeFactory::createFromJson(const QJsonObject &json)
{
    QString role = json["role"].toString();
    Employee *emp = create(role);
    if (emp) emp->fromJson(json);
    return emp;
}

Employee* EmployeeFactory::createDefault(const QString &role)
{
    Employee *emp = create(role);
    if (!emp) return nullptr;
    // Assign auto-generated id
    // (id will be set properly by the dialog/repository)
    return emp;
}

bool EmployeeFactory::isValidRole(const QString &role)
{
    return availableRoles().contains(role);
}

QStringList EmployeeFactory::availableRoles()
{
    return {"Developer", "Manager", "Designer", "Analyst"};
}
