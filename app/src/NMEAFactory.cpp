#include "NMEAFactory.hpp"
#include "NMEAConfig.hpp"

#include "RMCMessage.hpp"
#include "GLLMessage.hpp"
#include "ZDAMessage.hpp"
#include "VTGMessage.hpp"

std::shared_ptr<NMEAStandardMessage> NMEAFactory::createMessage(const std::string& nmea_string)
{
    const std::string messageID = nmea_string.substr(3, 3);
#ifdef NMEA_RMC_SUPPORT
    if (messageID == "RMC") {
        return std::make_shared<RMCMessage>(nmea_string);
    }
#endif
#ifdef NMEA_GLL_SUPPORT
    if (messageID == "GLL") {
        return std::make_shared<GLLMessage>(nmea_string);
    }
#endif
#ifdef NMEA_ZDA_SUPPORT
    if (messageID == "ZDA") {
        return std::make_shared<ZDAMessage>(nmea_string);
    }
#endif
#ifdef NMEA_VTG_SUPPORT
    if (messageID == "VTG") {
        return std::make_shared<VTGMessage>(nmea_string);
    }
#endif
    return nullptr;
}
