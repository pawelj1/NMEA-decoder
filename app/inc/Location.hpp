#pragma once

#include <string>

class Location {
private:
    unsigned char latitude_degree{};
    double latitude_minute{};
    char ns_hemi{};
    unsigned char longitude_degree{};
    double longitude_minute{};
    char we_hemi{};
public:
    Location() {}
    Location(const std::string& latitude_value, const std::string& ns_hemi_value, const std::string& longitude_value, const std::string& we_hemi_value);
    unsigned char getLatitudeDegree() { return this->latitude_degree; }
    double getLatitudeMinute() { return this->latitude_minute; }
    char getNSHemi() { return this->ns_hemi; }
    unsigned char getLongitudeDegree() { return this->longitude_degree; }
    double getLongitudeMinute() { return this->longitude_minute; }
    char getWEHemi() { return this->we_hemi; }
};
