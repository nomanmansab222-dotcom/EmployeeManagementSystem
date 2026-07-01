#pragma once
#ifndef ISERIALIZABLE_H
#define ISERIALIZABLE_H

#include <QJsonObject>
#include <QString>

// Pure abstract interface for serializable entities (Abstraction)
class ISerializable {
public:
    virtual ~ISerializable() = default;
    virtual QJsonObject toJson() const = 0;
    virtual void fromJson(const QJsonObject &json) = 0;
    virtual QString serialize() const = 0;
};

#endif // ISERIALIZABLE_H
