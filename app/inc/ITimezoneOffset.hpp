#pragma once

#include "TimezoneOffset.hpp"

class ITimezoneOffset {
protected:
    TimezoneOffset timezone_offset;
public:
    virtual ~ITimezoneOffset() = default;
    virtual TimezoneOffset getTimezoneOffset() const { return this->timezone_offset; }
};
