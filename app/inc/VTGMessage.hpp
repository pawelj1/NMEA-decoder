#pragma once

#include "NMEAStandardMessage.hpp"
#include "ISpeed.hpp"
#include "IMagneticVariation.hpp"
#include <string>

class VTGMessage : public NMEAStandardMessage, public ISpeed, public IMagneticVariation {
    using ISpeed::speed;
    using IMagneticVariation::magnetic_variation;
public:
    char mode{};
    VTGMessage(std::string nmea_input);
};
