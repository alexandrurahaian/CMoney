//
// Created by alexa on 20/08/2026.
//

#include "Duration.h"
#include "DateObject.h"
#include <algorithm>
#include <chrono>
#include <ctime>

int Duration::compare(const Duration& dur) const {
    if (seconds < dur.seconds) return -1;
    if (seconds > dur.seconds) return 1;
    return 0;
}

Duration Duration::add(const Duration &dur) {
    int64_t _seconds = std::clamp(seconds + dur.seconds, static_cast<int64_t>(0), LLONG_MAX);
    return {_seconds};
}

Duration Duration::subtract(const Duration& dur) {
    int64_t _seconds = std::clamp(seconds - dur.seconds, static_cast<int64_t>(0), LLONG_MAX);
    return {_seconds};
}

Duration Duration::getDurationFromDateObjects(const DateObject &startDate, const DateObject &endDate) {
    Duration dur1 = {0, startDate.year(), startDate.month(), startDate.day(), startDate.hour(), startDate.minute(), startDate.second()};
    Duration dur2 = {0, endDate.year(), endDate.month(), endDate.day(), endDate.hour(), endDate.minute(), endDate.second()};

    return dur1.subtract(dur2);
}

Duration Duration::getDurationFromEpoch(const DateObject& endDate) {
    std::tm timeInfo = {};
    timeInfo.tm_year = endDate.year() - 1900;
    timeInfo.tm_mon = endDate.month() - 1;
    timeInfo.tm_mday = endDate.day();
    timeInfo.tm_hour = endDate.hour();
    timeInfo.tm_min = endDate.minute();
    timeInfo.tm_sec = endDate.second();
    timeInfo.tm_isdst = -1;

    std::time_t localTime = std::mktime(&timeInfo);
    if (localTime == -1)
        return {0};

    std::tm local_tm = {};
    localtime_s(&local_tm, &localTime);
    return {localTime};
}

Duration Duration::fromHours(const int64_t hours) {
    return {hours * 3600};
}
