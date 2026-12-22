#pragma once

#include <array>
#include <stdexcept>
#include <string>
#include <vector>

class NMEAStandardMessage
{
protected:
    std::array<char, 2> talkerID;
    std::array<char, 3> sentenceID;
    std::vector<std::string> splitByComma(const std::string& input);
    NMEAStandardMessage(std::string nmea_input): talkerID({ nmea_input[1], nmea_input[2] }), sentenceID({ nmea_input[3], nmea_input[4], nmea_input[5] }) {
        if (!checksumValidation(nmea_input)) {
            throw std::invalid_argument("Invalid checksum");
        }
    }

public:
    std::array<char, 2> getTalkerID() { return this->talkerID; }
    std::array<char, 3> getSentenceID() { return this->sentenceID; }
    virtual ~NMEAStandardMessage() = default;
    bool  checksumValidation(const std::string& nmea_string);
};
