#pragma once

#include "NMEAStandardMessage.hpp"
#include <memory>
#include <string>

class NMEAFactory {
public:
    static std::shared_ptr<NMEAStandardMessage> createMessage(const std::string& nmea_string);
};
