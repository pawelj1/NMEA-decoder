#include "RMCMessage.hpp"

RMCMessage::RMCMessage(std::string nmea_input): NMEAStandardMessage(nmea_input) {
    auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
    this->time = UTC(data_fields[1]);
    this->status = data_fields[2][0];
    this->location = Location(data_fields[3], data_fields[4], data_fields[5], data_fields[6]);
    this->speed = Speed(data_fields[7], data_fields[8]);
    this->date = Date(data_fields[9]);
    this->magnetic_variation = MagneticVariation(data_fields[10], data_fields[11]);
}
