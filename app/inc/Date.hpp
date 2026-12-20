#pragma once

#include <string>

class Date {
private:
    unsigned char day{};
    unsigned char month{};
    int year{};
public:
    Date() {}
    Date(const std::string& value);
    Date(const std::string& day_value, const std::string& month_value, const std::string& year_value);
    unsigned char getDay()  const { return this->day; }
    unsigned char getMonth() const  { return this->month; }
    int getYear() { return this->year; }
    unsigned char getWeekDay(); //Sunday = 0
};
