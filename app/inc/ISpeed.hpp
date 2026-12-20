#pragma once

#include "Speed.hpp"

class ISpeed {
protected:
    Speed speed;
public:
    virtual ~ISpeed() = default;
    virtual Speed getSpeed() const { return this->speed; }
};
