#include "ZDAMessage.hpp"

ZDAMessage::ZDAMessage(std::string nmea_input) : NMEAStandardMessage(nmea_input) {
    auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
    this->time = UTC(data_fields[1]);
    this->date = Date(data_fields[2], data_fields[3], data_fields[4]);
    this->timezone_offset = TimezoneOffset(data_fields[5], data_fields[6]);
}
