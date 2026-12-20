#include "NMEAStandardMessage.hpp"
#include <sstream>

bool NMEAStandardMessage::checksumValidation(const std::string& nmea_string)
{
    unsigned char checksum = 0x00;
    unsigned int endOfMessage = nmea_string.find('*');
    for (unsigned int i = 1; i < endOfMessage; i++) {
        checksum ^= static_cast<unsigned char> (nmea_string[i]);
    }
    unsigned char checksumFromString = std::stoi(nmea_string.substr(endOfMessage + 1, 2), nullptr, 16);
    return checksum == checksumFromString;
}

std::vector<std::string> NMEAStandardMessage::splitByComma(const std::string& input) {
    std::vector<std::string> result;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ',')) {
        result.push_back(token);
    }

    return result;
}
