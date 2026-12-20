#pragma once

#include "NMEAStandardMessage.hpp"
#include "ITime.hpp"
#include "IDate.hpp"
#include "ITimezoneOffset.hpp"
#include <string>

class ZDAMessage : public NMEAStandardMessage, public ITime, public IDate, public ITimezoneOffset {
    using ITime::time;
    using IDate::date;
    using ITimezoneOffset::timezone_offset;
public:
    ZDAMessage(std::string nmea_input);
};
