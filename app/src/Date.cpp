#include "Date.hpp"
#include <stdexcept>

Date::Date(const std::string& value): Date(value.substr(0, 2), value.substr(2, 2), std::string("20")+value.substr(4, 2)){}

Date::Date(const std::string& day_value, const std::string& month_value, const std::string& year_value): year(std::stoi(year_value))
{
    unsigned char dd = std::stoi(day_value);
    if (dd > 31 || dd < 1) {
        throw std::invalid_argument("Day value needs to be between 1 and 31");
    }
    else {
        this->day = dd;
    }

    unsigned char mm = std::stoi(month_value);
    if (mm > 12 || mm < 1 ) {
        throw std::invalid_argument("Month value needs to be between 1 and 12");
    }
    else {
        this->month = mm;
    }
}

unsigned char Date::getWeekDay()
{
    /*using Sakamoto's algorithm*/
    constexpr int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    unsigned char d = this->day;
    unsigned char m = this->month;
    int y = this->year;

    if (m < 3) y--;
    return (y + y / 4 - y / 100 + y / 400 + t[--m] + d) % 7;

}
