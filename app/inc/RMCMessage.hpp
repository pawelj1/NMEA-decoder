#pragma once

#include "NMEAStandardMessage.hpp"
#include "ITime.hpp"
#include "ILocation.hpp"
#include "IDate.hpp"
#include "ISpeed.hpp"
#include "IMagneticVariation.hpp"
#include <string>

class RMCMessage: public NMEAStandardMessage, public ITime, public ILocation, public IDate, public ISpeed, public IMagneticVariation {
    using ITime::time;
    using ILocation::location;
    using IDate::date;
    using ISpeed::speed;
    using IMagneticVariation::magnetic_variation;
public:
    char status;

    RMCMessage(std::string nmea_input);

};
