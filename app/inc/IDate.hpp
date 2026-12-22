#pragma once

#include "Date.hpp"

class IDate {
protected:
    Date date;
public:
    virtual ~IDate() = default;
    virtual Date getDate() const { return this->date; }
};
