#include "Location.hpp"
#include <stdexcept>

Location::Location(const std::string& latitude_value, const std::string& ns_hemi_value, const std::string& longitude_value, const std::string& we_hemi_value)
{
    if (latitude_value.size() < 4) {
        throw std::invalid_argument("Latitude std::string too short");
    }

    unsigned char lat_deg = std::stoi(latitude_value.substr(0, 2));
    if (lat_deg > 90) {
        throw std::invalid_argument("Latitude over 90 degree");
    }
    else {
        this->latitude_degree = lat_deg;
    }

    double lat_min = std::stod(latitude_value.substr(2, latitude_value.size() - 2));
    if (lat_min >= 60) {
        throw std::invalid_argument("Latitude over 60 minute");
    }
    else {
        this->latitude_minute = lat_min;
    }

    if (longitude_value.size() < 5) {
        throw std::invalid_argument("Longitude std::string too short");
    }
    unsigned char lon_deg = std::stoi(longitude_value.substr(0, 3));
    if (lon_deg > 180) {
        throw std::invalid_argument("Longitude over 180 degree");
    }
    else {
        this->longitude_degree = lon_deg;
    }

    double lon_min = std::stod(longitude_value.substr(3, longitude_value.size() - 3));
    if (lon_min >= 60) {
        throw std::invalid_argument("Longitude over 60 minute");
    }
    else {
        this->longitude_minute = lon_min;
    }

    if ((ns_hemi_value != std::string("N")) && (ns_hemi_value != std::string("S"))) {
        throw std::invalid_argument("Invalid N/S hemisphere value");
    }
    else {
        this->ns_hemi = ns_hemi_value[0];
    }

    if ((we_hemi_value != std::string("W")) && (we_hemi_value != std::string("E"))) {
        throw std::invalid_argument("Invalid W/E hemisphere value");
    }
    else {
        this->we_hemi = we_hemi_value[0];
    }
}
