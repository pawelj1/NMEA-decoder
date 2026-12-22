#pragma once

#include "Location.hpp"

class ILocation {
protected:
    Location location;
public:
    virtual ~ILocation() = default;
    virtual Location getLocation() const { return this->location; }
};
