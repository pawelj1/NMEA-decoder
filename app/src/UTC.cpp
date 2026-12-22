#include "UTC.hpp"
#include <stdexcept>

UTC::UTC(const std::string& value) //value in format hhmmss.s
{
    unsigned char hh = std::stoi(value.substr(0, 2));
    unsigned char mm = std::stoi(value.substr(2, 2));
    double ss = std::stod(value.substr(4, value.size() - 4));
    if (hh >= 24 || mm >= 60 || ss >= 60) {
        throw std::invalid_argument("Invalid time format: hour needs to be < 24, minute and second < 60");
    }
    else {
        this->hour = hh;
        this->minute = mm;
        this->second = ss;
    }
}
