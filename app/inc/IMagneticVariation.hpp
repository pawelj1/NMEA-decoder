#pragma once

#include "MagneticVariation.hpp"

class IMagneticVariation {
protected:
    MagneticVariation magnetic_variation;
public:
    virtual ~IMagneticVariation() = default;
    virtual MagneticVariation getMagneticVariation() const { return this->magnetic_variation; }
};
