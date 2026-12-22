#pragma once

#include <string>

class TimezoneOffset {
private:
    char hour{};
    unsigned char minute{};
public:
    TimezoneOffset() {}
    TimezoneOffset(std::string offset_hour, std::string offset_minute);
    unsigned char getMinute() const { return this->minute; }
    char getHour() const { return this->hour; }
};
