#include "GLLMessage.hpp"

GLLMessage::GLLMessage(std::string nmea_input) : NMEAStandardMessage(nmea_input) {
    auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
    this->location = Location(data_fields[1], data_fields[2], data_fields[3], data_fields[4]);
    this->time = UTC(data_fields[5]);
    this->status = data_fields[6][0];
}
