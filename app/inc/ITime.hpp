#pragma once

#include "UTC.hpp"

class ITime {
protected:
    UTC time;
public:
    virtual ~ITime() = default;
    virtual UTC getTime() const { return this->time; }
};
