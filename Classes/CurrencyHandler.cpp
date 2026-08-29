//
// Created by alexa on 19/08/2026.
//

#include "CurrencyHandler.h"
#include "../Classes/DateObject.h"
#include "../Classes/Duration.h"
#include <fstream>
#include <string>
#include <unordered_map>
#include <chrono>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <iostream>
#include "../Headers/Utility.h"
constexpr char COMMENT_CHAR = '#';
constexpr std::string_view URL = "https://api.frankfurter.dev/v2/rates?base=EUR";

using json = nlohmann::json;

bool CurrencyHandler::loadRates() {
    std::ifstream ratesFile("./Configs/conversion_rates.cmcfg");
    if (!ratesFile.is_open()) return false;

    std::string line;
    while (std::getline(ratesFile, line)) {
        if (line.empty() || line.find(COMMENT_CHAR) != std::string::npos || line.find('=') == std::string::npos) continue;

        size_t equalPos = line.find_first_of('=');
        std::string isoName = line.substr(0, equalPos);

        if (line[0] == '!') { // date line
            isoName = line.substr(1, equalPos - 1);
            std::string dateStr = line.substr(equalPos + 1);
            DateObject rateDate = DateObject::GetDateObjectFromString(dateStr, globalConfig::date_format);
            auto now = std::chrono::system_clock::now();
            auto secondsUnix = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count();

            Duration currentDurationSinceEpoch = {secondsUnix};
            Duration elapsedTime = Duration::getDurationFromEpoch(rateDate);
            Duration age = {currentDurationSinceEpoch.getTotalSeconds() - elapsedTime.getTotalSeconds()};
            Duration maxAllowedAge = Duration::fromHours(12);
            if (age.getTotalSeconds() >= maxAllowedAge.getTotalSeconds()) {
                fetchMostRecentRates();
                return false;
            }
            continue;
        }

        size_t lastValidChar = isoName.find_last_not_of(" \t");
        if (lastValidChar != std::string::npos) isoName.erase(lastValidChar + 1);
        else continue; // invalid name

        size_t firstValidChar = isoName.find_first_not_of(" \t");
        if (firstValidChar != std::string::npos) isoName.erase(0, firstValidChar);

        try {
            double conversionRate = std::stod(line.substr(equalPos+1));
            ratesToEuro.emplace(isoName, conversionRate);
        }
        catch (const std::exception& e) {
            return false;
        }
    }

    return true;
}

bool CurrencyHandler::loadSymbols() {
    std::ifstream symbolsFile("./Configs/currencies.cmcfg");
    if (!symbolsFile.is_open()) return false;

    std::string line;
    while (std::getline(symbolsFile, line)) {
        if (line.empty() || line.find(COMMENT_CHAR) != std::string::npos || line.find('=') == std::string::npos) continue;

        size_t equalPos = line.find_first_of('=');
        std::string isoName = line.substr(0, equalPos);
        std::string symbol = line.substr(equalPos+1);

        size_t lastValidChar = isoName.find_last_not_of(" \t");
        if (lastValidChar != std::string::npos) isoName.erase(lastValidChar + 1);
        else continue;

        lastValidChar = symbol.find_last_not_of(" \t");
        if (lastValidChar != std::string::npos) symbol.erase(lastValidChar + 1);
        else continue;

        size_t firstValidChar = isoName.find_first_not_of(" \t");
        if (firstValidChar != std::string::npos) isoName.erase(0, firstValidChar);

        firstValidChar = symbol.find_first_not_of(" \t");
        if (firstValidChar != std::string::npos) symbol.erase(0, firstValidChar);

        currencies.emplace(isoName, symbol);
    }

    return true;
}
bool UpdateRateFile(const std::unordered_map<std::string, double>& newRates) {
    std::stringstream newRateBuffer;
    std::stringstream newDefaultBuffer;

    DateObject updateDate = DateObject::GetCurrentDate();
    {
        std::ifstream oldConversionRateFile("./Configs/conversion_rates.cmcfg");
        std::ifstream oldDefaultConversionRateFile("./Configs/default_conversion_rates.cmcfg");

        newRateBuffer << std::setprecision(15);
        newRateBuffer << std::setprecision(15);

        std::string line;
        if (oldConversionRateFile.is_open()) {
            while (std::getline(oldConversionRateFile, line)) {
                if (line.empty() || line.find(COMMENT_CHAR) != std::string::npos) {
                    newRateBuffer << line << "\n";
                } else break;
            }
        }

        if (oldDefaultConversionRateFile.is_open()) {
            while (std::getline(oldDefaultConversionRateFile, line)) {
                if (line.empty() || (line.find(COMMENT_CHAR) != std::string::npos && line.find("Generated") == std::string::npos)) {
                    newDefaultBuffer << line << "\n";
                } else if (line.find("Generated") != std::string::npos) {
                    newDefaultBuffer << "# Generated: " << updateDate.AsString(true) << "\n";
                } else break;
            }
        }
    }

    newRateBuffer << "!LAST_UPDATE_DATE=" << updateDate.AsString(true) << "\n";
    for (const auto& [currency, rate] : newRates) {
        newRateBuffer << currency << "=" << rate << "\n";
        newDefaultBuffer << currency << "=" << rate << "\n";
    }

    {
        std::ofstream newConversionRateFile("./Configs/conversion_rates_new.cmcfg");
        std::ofstream newDefaultConversionRateFile("./Configs/default_conversion_rates_new.cmcfg");

        if (!newConversionRateFile.is_open() || !newDefaultConversionRateFile.is_open()) {
            return false;
        }

        newConversionRateFile << newRateBuffer.str();
        newDefaultConversionRateFile << newDefaultBuffer.str();
    }

    try {
        std::filesystem::copy_file("./Configs/conversion_rates_new.cmcfg",
                     "./Configs/conversion_rates.cmcfg",
                     std::filesystem::copy_options::overwrite_existing);

        std::filesystem::copy_file("./Configs/default_conversion_rates_new.cmcfg",
                     "./Configs/default_conversion_rates.cmcfg",
                     std::filesystem::copy_options::overwrite_existing);

        std::filesystem::remove("./Configs/conversion_rates_new.cmcfg");
        std::filesystem::remove("./Configs/default_conversion_rates_new.cmcfg");
    }
    catch (const std::filesystem::filesystem_error &e) {
        std::cerr << "Filesystem Error: " << e.what() << "\n";
        return false;
    }

    return true;
}
bool CurrencyHandler::fetchMostRecentRates() {

    if (!HasNetworkConnection()) {
        std::cout << "No network connection. Cannot fetch most recent rates!" << std::endl;
        return false;
    }

    cpr::Response response = cpr::Get(
        cpr::Url(URL),
        cpr::Header{{"User-Agent", "CMoney"}}
    );

    if (response.status_code == 200) {
        json responseJson = json::parse(response.text);
        std::unordered_map<std::string, double> rates;

        for (const auto& item : responseJson) {
            const std::string isoName = item["quote"].get<std::string>();
            const double rate = item["rate"].get<double>();
            rates[isoName] = rate;
        }
        const bool updateRes = UpdateRateFile(rates);
        std::cout << "Updated rates." << std::endl;
        return updateRes;
    }
    std::cout << "Failed to update rates." << std::endl;
    return false;
}
