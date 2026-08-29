//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_CONFIGURATION_H
#define CMONEY_CONFIGURATION_H
#include "Enums.h"
#include <string>

Date GetDateFromString(const std::string_view& str);
Currency GetCurrencyFromString(const std::string& str);
TimeUnit GetTimeUnitFromString(const std::string& str);
std::string_view GetStringFromCurrency(const Currency& currency);
std::string GetStringFromAccountType(const AccountType& accType);
AccountType GetAccountTypeFromString(const std::string& str);
std::string_view GetStringFromTimeUnit(const TimeUnit& tu);
std::string_view GetStringFromDate(const Date& date);
TransactionType GetTransactionTypeFromString(const std::string &transactionType);
TransactionDeleteOption GetTransactionDeleteOptionFromString(const std::string& str);

bool LoadConfigurationFromFile();
bool SaveConfigurationFile();
#endif //CMONEY_CONFIGURATION_H
