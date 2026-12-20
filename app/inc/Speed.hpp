#pragma once

#include <string>

class Speed {
private:
    float speed{}; //speed in km/h
    static constexpr float KM_IN_MILE = 1.852f;
    static constexpr float MS_IN_KMH = 3600.0f /*s in h*/ / 1000.0f /*m in km*/;
    float track{};
public:
    Speed() {}
    Speed(const std::string& speed_value, const std::string& track_value); //input speed_value using knots
    Speed(const std::string& speed_value, const std::string& unit, const std::string& track_value); //input speed_value using defined unit
    float getSpeedKmH() const { return this->speed; };
    float getSpeedKnots() const { return this->speed / KM_IN_MILE; }; //one knot is one nautical mile per hour
    float getSpeedMS() const  { return this->speed / MS_IN_KMH; }
    float getTrack() const { return this->track; }
};
