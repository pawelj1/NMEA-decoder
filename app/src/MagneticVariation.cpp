#include "MagneticVariation.hpp"
#include <stdexcept>

MagneticVariation::MagneticVariation(float value)
{
    if (value > 180 || value < -180) {

        throw std::invalid_argument("Invalid magnetic variation: it must be in range +/- 180 degree");
    }
    variation = value;

}

MagneticVariation::MagneticVariation(const std::string& value, const std::string& direction)
{
    if (!direction.empty()&&!value.empty()) {
        if (direction != std::string("E") && direction != std::string("W")) {

            throw std::invalid_argument("Invalid direction: must be 'E' or 'W'");
        }

        float parsed = std::stof(value);
        if (parsed>180||parsed<-180) {

            throw std::invalid_argument("Invalid magnetic variation: it must be in range +/- 180 degree");
        }
        variation = (direction[0] == 'E') ? parsed : -parsed;
    }
}
