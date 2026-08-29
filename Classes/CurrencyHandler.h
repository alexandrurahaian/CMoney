//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_CURRENCYHANDLER_H
#define CMONEY_CURRENCYHANDLER_H
#include <string>
#include <unordered_map>
#include "DateObject.h"

class CurrencyHandler {
public:
    inline static std::unordered_map<std::string, std::string> currencies;
    inline static std::unordered_map<std::string, double> ratesToEuro;
    inline static DateObject rateDate;

    static bool loadSymbols();
    static bool loadRates();
    static bool fetchMostRecentRates();
};


#endif //CMONEY_CURRENCYHANDLER_H
