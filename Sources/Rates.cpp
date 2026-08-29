//
// Created by alexa on 28/08/2026.
//
#include "../Headers/Rates.h"
#include "../Headers/Enums.h"
#include "../Headers/Configs.h"
#include <unordered_map>
#include <fstream>
#include <iostream>
#include <string>

#include "../Headers/Configuration.h"

std::unordered_map<Currency, double> GetConversionRates() {
    static const std::unordered_map<Currency, double> rates = []() {
        std::unordered_map<Currency, double> fetchedRates;
        std::string filePath = USED_DEFAULT_RATES ? "./Configs/default_conversion_rates.cmcfg"
                                                  : "./Configs/conversion_rates.cmcfg";
        std::ifstream file(filePath);

        if (!file.is_open()) {
            std::cerr << "Failed to open rates file: " << filePath << '\n';
            return fetchedRates;
        }

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#' || line[0] == '!') continue;

            size_t equalPos = line.find('=');
            if (equalPos == std::string::npos) continue;

            std::string isoName = line.substr(0, equalPos);
            double rate = std::stod(line.substr(equalPos + 1));

            fetchedRates[GetCurrencyFromString(isoName)] = rate;
        }

        return fetchedRates;
    }();

    return rates;
}

double GetConversionRate(Currency currency, const std::unordered_map<Currency, double>& rates) {
    auto it = rates.find(currency);
    if (it != rates.end()) {
        return it->second;
    }
    return 1.0;
}

double GetConvertedRate(Currency oldCurrency, Currency newCurrency, double amount) {
    if (oldCurrency == newCurrency) return amount;

    const auto& rates = GetConversionRates();
    double oldRate = GetConversionRate(oldCurrency, rates);
    double newRate = GetConversionRate(newCurrency, rates);

    if (oldRate <= 0.0) return 0.0;

    return (amount / oldRate) * newRate;
}
