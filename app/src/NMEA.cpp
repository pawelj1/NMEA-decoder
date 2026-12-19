/*
 * NMEA.cpp
 *
 *  Created on: Jul 20, 2025
 *      Author: Paweł
 */

#include "NMEA.hpp"







map<string, float> SPEED_UNITS_MULTIPIERS{
    {"K",1.0 }, //km/h
    {"N",1.852} // knots
};


MagneticVariation::MagneticVariation(float value)
{
    if (value > 180 || value < -180) {

        throw std::invalid_argument("Invalid magnetic variation: it must be in range +/- 180 degree");
    }
    variation = value;

}

MagneticVariation::MagneticVariation(const string& value, const string& direction)
{
    if (!direction.empty()&&!value.empty()) {
        if (direction != string("E") && direction != string("W")) {

            throw std::invalid_argument("Invalid direction: must be 'E' or 'W'");
        }

        float parsed = std::stof(value);
        if (parsed>180||parsed<-180) {

            throw std::invalid_argument("Invalid magnetic variation: it must be in range +/- 180 degree");
        }
        variation = (direction[0] == 'E') ? parsed : -parsed;
    }
}

UTC::UTC(const string& value) //value in format hhmmss.s
{
    unsigned char hh = stoi(value.substr(0, 2));
    unsigned char mm = stoi(value.substr(2, 2));
    double ss = stod(value.substr(4, value.size() - 4));
    if (hh >= 24 || mm >= 60 || ss >= 60) {
        throw invalid_argument("Invalid time format: hour needs to be < 24, minute and second < 60");
    }
    else {
        this->hour = hh;
        this->minute = mm;
        this->second = ss;
    }
}

Speed::Speed(const string& speed_value, const string& track_value)
{
    this->speed = stof(speed_value);
    this->track = stof(track_value);
}

Speed::Speed(const string& speed_value, const string& unit, const string& track_value)
{
    if (SPEED_UNITS_MULTIPIERS.find(unit) == SPEED_UNITS_MULTIPIERS.end()){
        throw invalid_argument("Unknown speed unit");
    } else {
        float multiplier = SPEED_UNITS_MULTIPIERS[unit];
        this->speed = stof(speed_value) * multiplier;
        this->track = stof(track_value);
    }
}

Date::Date(const string& value): Date(value.substr(0, 2), value.substr(2, 2), string("20")+value.substr(4, 2)){}

Date::Date(const string& day_value, const string& month_value, const string& year_value): year(stoi(year_value))
{
    unsigned char dd = stoi(day_value);
    if (dd > 31 || dd < 1) {
        throw invalid_argument("Day value needs to be between 1 and 31");
    }
    else {
        this->day = dd;
    }

    unsigned char mm = stoi(month_value);
    if (mm > 12 || mm < 1 ) {
        throw invalid_argument("Month value needs to be between 1 and 12");
    }
    else {
        this->month = mm;
    }
}

unsigned char Date::getWeekDay()
{
    /*using Sakamoto's algorithm*/
    constexpr int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    unsigned char d = this->day;
    unsigned char m = this->month;
    int y = this->year;

    if (m < 3) y--;
    return (y + y / 4 - y / 100 + y / 400 + t[--m] + d) % 7;

}

Location::Location(const string& latitude_value, const string& ns_hemi_value, const string& longitude_value, const string& we_hemi_value)
{
    if (latitude_value.size() < 4) {
        throw invalid_argument("Latitude string too short");
    }

    unsigned char lat_deg = stoi(latitude_value.substr(0, 2));
    if (lat_deg > 90) {
        throw invalid_argument("Latitude over 90 degree");
    }
    else {
        this->latitude_degree = lat_deg;
    }

    double lat_min = stod(latitude_value.substr(2, latitude_value.size() - 2));
    if (lat_min >= 60) {
        throw invalid_argument("Latitude over 60 minute");
    }
    else {
        this->latitude_minute = lat_min;
    }



    if (longitude_value.size() < 5) {
        throw invalid_argument("Longitude string too short");
    }
    unsigned char lon_deg = stoi(longitude_value.substr(0, 3));
    if (lon_deg > 180) {
        throw invalid_argument("Longitude over 180 degree");
    }
    else {
        this->longitude_degree = lon_deg;
    }

    double lon_min = stod(longitude_value.substr(3, longitude_value.size() - 3));
    if (lon_min >= 60) {
        throw invalid_argument("Longitude over 60 minute");
    }
    else {
        this->longitude_minute = lon_min;
    }

    if ((ns_hemi_value != string("N")) && (ns_hemi_value != string("S"))) {
        throw invalid_argument("Invalid N/S hemisphere value");
    }
    else {
        this->ns_hemi = ns_hemi_value[0];
    }

    if ((we_hemi_value != string("W")) && (we_hemi_value != string("E"))) {
        throw invalid_argument("Invalid W/E hemisphere value");
    }
    else {
        this->we_hemi = we_hemi_value[0];
    }
}

bool NMEAStandardMessage::checksumValidation(const string& nmea_string)
{
    unsigned char checksum = 0x00;
    unsigned int endOfMessage = nmea_string.find('*');
    for (unsigned int i = 1; i < endOfMessage; i++) {
        checksum ^= static_cast<unsigned char> (nmea_string[i]);
    }
    unsigned char checksumFromString = stoi(nmea_string.substr(endOfMessage + 1, 2), nullptr, 16);
    return checksum == checksumFromString;
}



vector<std::string> NMEAStandardMessage::splitByComma(const std::string& input) {
    std::vector<std::string> result;
    std::stringstream ss(input);
    std::string token;

    while (getline(ss, token, ',')) {
        result.push_back(token);
    }

    return result;
}

TimezoneOffset::TimezoneOffset(string offset_hour, string offset_minute)
{
    int off_m, off_h;
    off_m = stoi(offset_minute);
    if (off_m < 0 || off_m>59) {
        throw invalid_argument("Timezone offset minute should be in range from 0 to 59");
    }
    else {
        this->minute = off_m;
    }

    off_h = stoi(offset_hour);
    if (off_h < -13 || off_h>13) {
        throw invalid_argument("Timezone offset hour should be in range +/- 13");
    }
    else {
        this->hour = off_h;
    }

}





