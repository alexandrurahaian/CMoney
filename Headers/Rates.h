//
// Created by alexa on 28/08/2026.
//

#ifndef CMONEY_RATES_H
#define CMONEY_RATES_H
#include <unordered_map>

enum class Currency : uint8_t;

std::unordered_map<Currency, double> GetConversionRates();
double GetConversionRate(Currency currency, const std::unordered_map<Currency, double>& rates);
double GetConvertedRate(Currency oldCurrency, Currency newCurrency, double amount);

#endif //CMONEY_RATES_H
