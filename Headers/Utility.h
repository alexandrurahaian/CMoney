//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_UTILITY_H
#define CMONEY_UTILITY_H
#include <string>
#include <string_view>
#include <vector>
#include "Enums.h"
constexpr std::string_view CURRENT_VERSION = "1.0.0";

class Account;
std::string GetLatestVersion();
bool HasNetworkConnection();
bool isValidCurrency(const std::string& str);
bool isValidAccountType(const std::string& str);
bool isValidDateFormat(const std::string& str);
bool isValidTimeUnit(const std::string& str);
bool isValidTransactionDeleteOption(const std::string& str);
AccountGroup GetAccountGroup(const AccountType& type);
std::string GetValidAccountTypes();
std::string GetValidCurrencies();
std::string GetValidTransactionTypes();
std::string GetValidTransactionDeleteOptions();
std::string GetValidTimeUnits();
std::string GetValidDateFormats();
std::string FormatCurrencyAmount(const Currency& currency, const double& amount);

#endif //CMONEY_UTILITY_H
