#include "Speed.hpp"
#include <map>
#include <stdexcept>

std::map<std::string, float> SPEED_UNITS_MULTIPIERS{
    {"K",1.0 }, //km/h
    {"N",1.852} // knots
};

Speed::Speed(const std::string& speed_value, const std::string& track_value)
{
    this->speed = std::stof(speed_value);
    this->track = std::stof(track_value);
}

Speed::Speed(const std::string& speed_value, const std::string& unit, const std::string& track_value)
{
    if (SPEED_UNITS_MULTIPIERS.find(unit) == SPEED_UNITS_MULTIPIERS.end()){
        throw std::invalid_argument("Unknown speed unit");
    } else {
        float multiplier = SPEED_UNITS_MULTIPIERS[unit];
        this->speed = std::stof(speed_value) * multiplier;
        this->track = std::stof(track_value);
    }
}
