#pragma once
#ifndef IDISPLAYABLE_H
#define IDISPLAYABLE_H

#include <QString>

// Pure abstract interface for displayable entities (Abstraction)
class IDisplayable {
public:
    virtual ~IDisplayable() = default;
    virtual QString getDisplayName() const = 0;
    virtual QString getSummary() const = 0;
    virtual void display() const = 0;
};

#endif // IDISPLAYABLE_H
