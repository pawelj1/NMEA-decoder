#include "TimezoneOffset.hpp"
#include <stdexcept>

TimezoneOffset::TimezoneOffset(std::string offset_hour, std::string offset_minute)
{
    int off_m, off_h;
    off_m = std::stoi(offset_minute);
    if (off_m < 0 || off_m>59) {
        throw std::invalid_argument("Timezone offset minute should be in range from 0 to 59");
    }
    else {
        this->minute = off_m;
    }

    off_h = std::stoi(offset_hour);
    if (off_h < -13 || off_h>13) {
        throw std::invalid_argument("Timezone offset hour should be in range +/- 13");
    }
    else {
        this->hour = off_h;
    }

}
