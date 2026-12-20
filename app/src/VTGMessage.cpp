#include "VTGMessage.hpp"

VTGMessage::VTGMessage(std::string nmea_input) : NMEAStandardMessage(nmea_input) {
    auto data_fields = NMEAStandardMessage::splitByComma(nmea_input);
    this->speed = Speed(data_fields[7], data_fields[8], data_fields[1]);
    if (!data_fields[3].empty() && !data_fields[1].empty()) {
        float mag_var = std::stod(data_fields[3]) - std::stod(data_fields[1]);
        this->magnetic_variation = MagneticVariation(mag_var);
    }
    this->mode = data_fields[9][0];
}
