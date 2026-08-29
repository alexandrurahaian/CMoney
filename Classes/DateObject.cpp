//
// Created by alexa on 20/08/2026.
//
#include "DateObject.h"
#include "../Headers/Enums.h"
#include <string>
#include <vector>
#include <chrono>

DateObject DateObject::GetDateObjectFromString(const std::string& str, Date date_format) {
    size_t start = 0;
    size_t end = str.find('-');
    std::vector<int> parts;

    while (end != std::string::npos) {
        std::string token = str.substr(start, end - start);
        parts.push_back(std::stoi(token));

        start = end + 1;
        end = str.find('-', start);
    }
    parts.push_back(std::stoi(str.substr(start)));

    if (parts.size() < 3) {
        return DateObject(1, 1, 1900, 0, 0, 0, date_format);
    }

    int day = 1, month = 1, year = 1111, hour = 0, minute = 0, second = 0;

    switch (date_format) {
        case Date::DDMMYY:
        case Date::DDMMYYYY:
            day   = parts[0];
            month = parts[1];
            year  = parts[2];
            break;
        case Date::MMDDYY:
        case Date::MMDDYYYY:
            month = parts[0];
            day   = parts[1];
            year  = parts[2];
            break;
        case Date::YYYYMMDD:
        case Date::YYMMDD:
            year  = parts[0];
            month = parts[1];
            day   = parts[2];
            break;
        case Date::UNKNOWN:
            day   = parts[0];
            month = parts[1];
            year  = parts[2];
            break;
    }
    if (year < 100) year += 2000;
    parts.clear();
    const size_t colonPos = str.find_first_of(':');
    if (colonPos != std::string::npos) {
        const std::string timeStr = str.substr(colonPos + 1);
        hour = std::stoi(timeStr.substr(0, 2));
        minute = std::stoi(timeStr.substr(2, 2));
        second = std::stoi(timeStr.substr(4, 2));
    }

    return {day, month, year, hour, minute, second, date_format};
}

bool DateObject::IsValidDateObject(const std::string &str, Date date_format) {
    DateObject attemptedParse = DateObject::GetDateObjectFromString(str, date_format);
    if (attemptedParse.year() == 1111 && attemptedParse.month() == 1 && attemptedParse.day() == 1)
        return false;
    return true;
}

int DateObject::CompareDate(const DateObject& dateToCompareTo) const {
    if (year_ != dateToCompareTo.year_)     return year_ < dateToCompareTo.year_ ? -1 : 1;
    if (month_ != dateToCompareTo.month_)   return month_ < dateToCompareTo.month_ ? -1 : 1;
    if (day_ != dateToCompareTo.day_)       return day_ < dateToCompareTo.day_ ? -1 : 1;
    if (hour_ != dateToCompareTo.hour_)     return hour_ < dateToCompareTo.hour_ ? -1 : 1;
    if (minute_ != dateToCompareTo.minute_) return minute_ < dateToCompareTo.minute_ ? -1 : 1;
    if (second_ != dateToCompareTo.second_) return second_ < dateToCompareTo.second_ ? -1 : 1;

    return 0;
}

DateObject DateObject::GetCurrentDate() {
    auto now = std::chrono::system_clock::now();
    auto localTime = std::chrono::zoned_time{std::chrono::current_zone(), now};
    auto lt = localTime.get_local_time();
    auto days = std::chrono::floor<std::chrono::days>(lt);
    std::chrono::year_month_day ymd{days};
    std::chrono::hh_mm_ss hms{lt - days};
    int year = static_cast<int>(ymd.year());
    int month = static_cast<int>(static_cast<unsigned>(ymd.month()));
    int day = static_cast<int>(static_cast<unsigned>(ymd.day()));

    int hour   = hms.hours().count();
    int minute = hms.minutes().count();
    int second = hms.seconds().count();

    return {day, month, year, hour, minute, second};
}

std::string DateObject::AsString(const bool includeTime, const Date& dateFormat) const {
    std::string parsed;

    const Date& dFormat = (dateFormat == Date::UNKNOWN ? dateFormat_ : dateFormat);

    std::string _day = std::to_string(day());
    std::string _month = std::to_string(month());
    if (day() <= 9) _day = '0'+_day;
    if (month() <= 9) _month = '0'+_month;

    switch (dFormat) {
        case Date::DDMMYY:
            parsed = std::format("{}-{}-{}", _day, _month, year() % 100);
            break;
        case Date::DDMMYYYY:
            parsed = std::format("{}-{}-{}", _day, _month, year());
            break;
        case Date::MMDDYY:
            parsed = std::format("{}-{}-{}", _month, _day, year() % 100);
            break;
        case Date::MMDDYYYY:
            parsed = std::format("{}-{}-{}", _month, _day, year());
            break;
        case Date::YYMMDD:
            parsed = std::format("{}-{}-{}", year() % 100, _month, _day);
            break;
        case Date::YYYYMMDD:
            parsed = std::format("{}-{}-{}", year(), _month, _day);
            break;
        default:
            parsed = std::format("{}-{}-{}", _day, _month, year());
            break;
    }
    std::string _hour = std::to_string(hour());
    std::string _minute = std::to_string(minute());
    std::string _second = std::to_string(second());
    if (hour() <= 9) _hour = '0'+_hour;
    if (minute() <= 9) _minute = '0'+_minute;
    if (second() <= 9) _second = '0'+_second;
    if (includeTime) parsed += ':' + std::format("{}{}{}", _hour, _minute, _second);
    return parsed;
}
