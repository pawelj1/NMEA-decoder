#pragma once

#include <string>

class UTC {
private:
    unsigned char hour{};
    unsigned char minute{};
    double second{};
public:
    UTC() {}
    UTC(const std::string& value);
    unsigned char getHour() { return this->hour; }
    unsigned char getMinute() { return this->minute; }
    double getSecond() { return this->second; }
};
