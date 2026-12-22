#pragma once

#include "NMEAStandardMessage.hpp"
#include "ITime.hpp"
#include "ILocation.hpp"
#include <string>

class GLLMessage : public NMEAStandardMessage, public ITime, public ILocation {
    using ITime::time;
    using ILocation::location;
public:
    char status;
    GLLMessage(std::string nmea_input);
};
