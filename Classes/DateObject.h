//
// Created by alexa on 20/08/2026.
//

#ifndef CMONEY_DATEOBJECT_H
#define CMONEY_DATEOBJECT_H

#include "../Headers/Enums.h"
#include "../Headers/Configs.h"
#include <string>

inline static Date defaultDateFormat = globalConfig::date_format;

class DateObject {
private:
    uint16_t year_{1900};
    uint8_t month_{1};
    uint8_t day_{1};
    uint8_t hour_{0};
    uint8_t minute_{0};
    uint8_t second_{0};
    Date dateFormat_{Date::DDMMYYYY};

public:
    DateObject() = default;

    DateObject(int day, int month, int year, int hour = 0, int minute = 0, int second = 0, Date format = Date::DDMMYYYY)
        : year_(static_cast<uint16_t>(year)),
          month_(static_cast<uint8_t>(month)),
          day_(static_cast<uint8_t>(day)),
          hour_(static_cast<uint8_t>(hour)),
          minute_(static_cast<uint8_t>(minute)),
          second_(static_cast<uint8_t>(second)),
          dateFormat_(format) {}

    int year() const { return year_; }
    int month() const { return month_; }
    int day() const { return day_; }
    int hour() const { return hour_; }
    int minute() const { return minute_; }
    int second() const { return second_; }
    Date format() const { return dateFormat_; }

    static DateObject GetDateObjectFromString(const std::string &str, Date date_format = Date::DDMMYYYY);
    static DateObject GetCurrentDate();
    static bool IsValidDateObject(const std::string& str, Date date_format = Date::DDMMYYYY);
    int CompareDate(const DateObject& dateToCompareTo) const;
    DateObject GetDateDifference(const DateObject& dateToDiff);
    std::string AsString(bool includeTime = false, const Date& dateFormat = Date::UNKNOWN) const;
    void setDateFormat(const Date& newDateFormat) {dateFormat_ = newDateFormat;};
};


#endif //CMONEY_DATEOBJECT_H
