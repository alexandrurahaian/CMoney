//
// Created by alexa on 19/08/2026.
//
#include "../Headers/Utility.h"
#include "../Headers/Configuration.h"
#include "../Headers/Enums.h"
#include <string_view>
#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include "../Classes/Account.h"

#pragma comment(lib, "wininet.lib")

using json = nlohmann::json;

std::string GetLatestVersion() {
    constexpr std::string_view url = "https://api.github.com/repos/alexandrurahaian/CMoney/releases/latest";
    cpr::Response r = cpr::Get(
        cpr::Url(url),
        cpr::Header{{"User-Agent", "CMoney"}}
        );

    if (r.status_code == 200) {
        json response_json = json::parse(r.text);
        const std::string tag_name = response_json["tag_name"];
        return tag_name;
    }
    else {
        std::cout << "Could not get latest version, error code: " << r.status_code << std::endl;
        return "?.?.?";
    }
}

bool HasNetworkConnection() {
    DWORD flags;
    return InternetGetConnectedState(&flags, 0);
}

AccountGroup GetAccountGroup(const AccountType& type) {
    switch (type) {
        case AccountType::Asset:
        case AccountType::Cash:
        case AccountType::Checking:
        case AccountType::Savings:
        case AccountType::Crypto:
        case AccountType::Investment:
            return AccountGroup::Assets;

        case AccountType::CreditCard:
        case AccountType::Loan:
            return AccountGroup::Liabilities;
        default:
            return AccountGroup::UNKNOWN;
    }
}

bool isValidCurrency(const std::string& str) {
    return GetCurrencyFromString(str) != Currency::UNKNOWN;
}

bool isValidAccountType(const std::string& str) {
    return GetAccountTypeFromString(str) != AccountType::UNKNOWN;
}

bool isValidDateFormat(const std::string &str) {
    return GetDateFromString(str) != Date::UNKNOWN;
}

bool isValidTimeUnit(const std::string &str) {
    return GetTimeUnitFromString(str) != TimeUnit::UNKNOWN;
}

bool isValidTransactionDeleteOption(const std::string& str) {
    return GetTransactionDeleteOptionFromString(str) != TransactionDeleteOption::UNKNOWN;
}

std::string GetValidAccountTypes() {
    std::string extractedValid;
    constexpr size_t accMapSize = AccountTypeMap.size();
    for (int i = 0; i < accMapSize; i++) {
        extractedValid += AccountTypeMap.at(i).first;
        if (i < accMapSize - 1) extractedValid += ", ";
    }
    if (extractedValid.empty()) return "Couldn't fetch valid account types.";
    return extractedValid;
}

std::string GetValidCurrencies() {
    std::string extractedValid;
    constexpr size_t currMapSize = CurrencyMap.size();
    for (int i = 0; i < currMapSize; i++) {
        extractedValid += CurrencyMap.at(i).first;
        if (i < currMapSize - 1) extractedValid += ", ";
    }

    if (extractedValid.empty()) return "Couldn't fetch valid currencies.";
    return extractedValid;
}

std::string GetValidDateFormats() {
    std::string extractedValid;
    constexpr size_t currMapSize = DateMap.size();
    for (int i = 0; i < currMapSize; i++) {
        extractedValid += DateMap.at(i).first;
        if (i < currMapSize - 1) extractedValid += ", ";
    }
    if (extractedValid.empty()) return "Couldn't fetch valid date formats.";
    return extractedValid;
}

std::string GetValidTimeUnits() {
    std::string extractedValid;
    constexpr size_t currMapSize = TimeUnitsMap.size();
    for (int i = 0; i < currMapSize; i++) {
        extractedValid += TimeUnitsMap.at(i).first;
        if (i < currMapSize - 1) extractedValid += ", ";
    }
    if (extractedValid.empty()) return "Couldn't fetch valid time units.";
    return extractedValid;
}

std::string GetValidTransactionDeleteOptions() {
    std::string extractedValid;
    constexpr size_t currMapSize = TransactionDeleteOptionsMap.size();
    for (int i = 0; i < currMapSize; i++) {
        extractedValid += TransactionDeleteOptionsMap.at(i).first;
        if (i < currMapSize - 1) extractedValid += ", ";
    }
    if (extractedValid.empty()) return "Couldn't fetch valid transaction delete options.";
    return extractedValid;
}

std::string GetValidTransactionTypes() {
    std::string extractedValid;
    constexpr size_t currMapSize = TransactionTypeMap.size();
    for (int i = 0; i < currMapSize; i++) {
        extractedValid += TransactionTypeMap.at(i).first;
        if (i < currMapSize - 1) extractedValid += ", ";
    }
    if (extractedValid.empty()) return "Couldn't fetch valid transaction types.";
    return extractedValid;
}

std::string FormatCurrencyAmount(const Currency& currency, const double& amount) {
    std::string formattedString;

    if (globalConfig::currency_position == 1) { // to the left
        return std::format("{} {}", GetStringFromCurrency(currency), amount);
    }

    return std::format("{} {}", amount, GetStringFromCurrency(currency));
}