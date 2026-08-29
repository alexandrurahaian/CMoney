//
// Created by alexa on 20/08/2026.
//

#ifndef CMONEY_DURATION_H
#define CMONEY_DURATION_H
#include <cstdint>
#include "../Headers/Enums.h"

class DateObject;
class Duration {
private:
    int64_t seconds = 0;
public:
    Duration() = default;

    Duration(const int64_t totalSeconds = 0, const int _years = 0, const int _months = 0, const int _days = 0, const int _hours = 0, const int _minutes = 0, const int _seconds = 0) {
        if (totalSeconds > 0) {
            seconds = totalSeconds;
            return;
        }
        const int64_t ySec = static_cast<int64_t>(_years)   * 365 * 86400;
        const int64_t mSec = static_cast<int64_t>(_months)  * 30  * 86400;
        const int64_t dSec = static_cast<int64_t>(_days)    * 86400;
        const int64_t hSec = static_cast<int64_t>(_hours)   * 3600;
        const int64_t minSec = static_cast<int64_t>(_minutes) * 60;

        seconds = ySec + mSec + dSec + hSec + minSec + _seconds;
    }

    int compare(const Duration& dur) const;
    Duration subtract(const Duration& dur);
    Duration add(const Duration& dur);
    static Duration getDurationFromDateObjects(const DateObject& startDate, const DateObject& endDate);
    static Duration getDurationFromEpoch(const DateObject& endDate);
    static Duration fromHours(const int64_t hours);
    int64_t totalDays() const {return seconds / 86400;}
    int getHours() const {return (seconds % 86400) / 3600;}
    int getMinutes() const {return (seconds % 3600) / 60;}
    int getSeconds() const {return (seconds % 60);}
    int64_t getTotalSeconds() const {return seconds;}
};


#endif //CMONEY_DURATION_H
