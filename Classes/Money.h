//
// Created by alexa on 23/08/2026.
//

#ifndef CMONEY_MONEY_H
#define CMONEY_MONEY_H

#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>
#include <cctype>

class Money {
private:
    long long rawUnits = 0;
    static constexpr int SCALE = 1000;

    static long long parseStringToRawUnits(const std::string& valueStr) {
        if (valueStr.empty()) return 0;

        size_t idx = 0;
        while (idx < valueStr.length() && std::isspace(valueStr[idx])) {
            idx++;
        }
        if (idx >= valueStr.length()) return 0;

        // Check sign
        bool isNegative = false;
        if (valueStr[idx] == '-') {
            isNegative = true;
            idx++;
        } else if (valueStr[idx] == '+') {
            idx++;
        }

        long long mainUnits = 0;
        long long fracUnits = 0;

        while (idx < valueStr.length() && std::isdigit(valueStr[idx])) {
            mainUnits = mainUnits * 10 + (valueStr[idx] - '0');
            idx++;
        }

        if (idx < valueStr.length() && valueStr[idx] == '.') {
            idx++;
            int digitsRead = 0;
            while (idx < valueStr.length() && std::isdigit(valueStr[idx]) && digitsRead < 3) {
                fracUnits = fracUnits * 10 + (valueStr[idx] - '0');
                digitsRead++;
                idx++;
            }

            while (digitsRead < 3) {
                fracUnits *= 10;
                digitsRead++;
            }
        }

        long long total = (mainUnits * SCALE) + fracUnits;
        return isNegative ? -total : total;
    }

public:
    // Default constructor
    Money() : rawUnits(0) {}
    Money(double value) {
        double roundedToCents = std::round(value * 100.0) / 100.0;

        rawUnits = std::llround(roundedToCents * SCALE);
    }
    Money(const std::string& valueStr) {
        rawUnits = parseStringToRawUnits(valueStr);
    }

    Money(long long raw) : rawUnits(raw) {}

    static double GetCorrectDouble(const std::string& value) {
        long long units = parseStringToRawUnits(value);
        return static_cast<double>(units) / SCALE;
    }

    void SetValue(const double newValue) {
        rawUnits = std::llround(newValue * SCALE);
    }

    double toDouble() const {
        return static_cast<double>(rawUnits) / SCALE;
    }
    bool operator==(const Money& other) const {
        return rawUnits == other.rawUnits;
    }

    bool operator<(const Money& other) const {
        return rawUnits < other.rawUnits;
    }

    bool operator>(const Money& other) const {
        return rawUnits > other.rawUnits;
    }

    long long getRawUnits() const {
        return rawUnits;
    }

    Money operator+(const Money& other) const {
        return Money(this->rawUnits + other.rawUnits);
    }

    Money operator-(const Money& other) const {
        return Money(this->rawUnits - other.rawUnits);
    }

    Money& operator+=(const Money& other) {
        this->rawUnits += other.rawUnits;
        return *this;
    }

    Money& operator-=(const Money& other) {
        this->rawUnits -= other.rawUnits;
        return *this;
    }
};

#endif //CMONEY_MONEY_H