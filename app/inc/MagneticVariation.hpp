#pragma once

#include <string>

class MagneticVariation {
private:
    float variation{}; //positive value means easterly variation
public:
    MagneticVariation() {}
    MagneticVariation(float value);
    MagneticVariation(const std::string& value, const std::string& direction);
    float getVariation() const { return this->variation; }
};
