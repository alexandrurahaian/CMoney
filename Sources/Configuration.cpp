//
// Created by alexa on 19/08/2026.
//
#include "../Headers/Configuration.h"
#include "../Headers/Enums.h"
#include <string>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <unordered_map>

#include "../Headers/Configs.h"

constexpr static char COMMENT_CHAR = '#';

Date GetDateFromString(const std::string_view& str) {
    auto it = std::find_if(DateMap.begin(), DateMap.end(),
        [&str](const auto& pair) {
            return pair.first == str;
        });

    if (it != DateMap.end()) return it->second;

    return Date::UNKNOWN;
}

Currency GetCurrencyFromString(const std::string& str) {
    auto it = std::lower_bound(CurrencyMap.begin(), CurrencyMap.end(), str,
        [](const auto& pair, std::string_view key) {
            return pair.first < key;
        });
    if (it != CurrencyMap.end() && it->first == str) return it->second;

    return Currency::UNKNOWN;
}

std::string_view GetStringFromDate(const Date& date) {
    static const auto ReverseDateMap = []() {
        std::unordered_map<Date, std::string_view> map;
        for (const auto& [str, curr] : DateMap) {
            map[curr] = str;
        }
        return map;
    }();

    if (auto it = ReverseDateMap.find(date); it != ReverseDateMap.end()) {
        return it->second;
    }

    return "UNKNOWN";
}

std::string_view GetStringFromTimeUnit(const TimeUnit& tu) {
    static const auto ReverseTimeUnitMap = []() {
        std::unordered_map<TimeUnit, std::string_view> map;
        for (const auto& [str, curr] : TimeUnitsMap) {
            map[curr] = str;
        }
        return map;
    }();

    if (auto it = ReverseTimeUnitMap.find(tu); it != ReverseTimeUnitMap.end()) {
        return it->second;
    }

    return "UNKNOWN";
}

std::string_view GetStringFromCurrency(const Currency& currency) {
    static const auto ReverseCurrencyMap = []() {
        std::unordered_map<Currency, std::string_view> map;
        for (const auto& [str, curr] : CurrencyMap) {
            map[curr] = str;
        }
        return map;
    }();

    if (auto it = ReverseCurrencyMap.find(currency); it != ReverseCurrencyMap.end()) {
        return it->second;
    }

    return "UNKNOWN";
}
std::string GetStringFromAccountType(const AccountType &accType) {
    static const auto ReverseAccountTypeMap = []() {
        std::unordered_map<AccountType, std::string> map;
        for (const auto& [str, curr] : AccountTypeMap) {
            map[curr] = str;
        }
        return map;
    }();

    if (auto it = ReverseAccountTypeMap.find(accType); it != ReverseAccountTypeMap.end()) {
        return it->second;
    }

    return "UNKNOWN";
}

TimeUnit GetTimeUnitFromString(const std::string& str) {
    auto it = std::find_if(TimeUnitsMap.begin(), TimeUnitsMap.end(),
        [&str](const auto& pair) {
            return pair.first == str;
        });

    if (it != TimeUnitsMap.end()) return it->second;

    return TimeUnit::UNKNOWN;
}

TransactionType GetTransactionTypeFromString(const std::string &transactionType) {
    auto it = std::find_if(TransactionTypeMap.begin(), TransactionTypeMap.end(),
        [&transactionType](const auto& pair) {
            return pair.first == transactionType;
        });

    if (it != TransactionTypeMap.end()) return it->second;

    return TransactionType::UNKNOWN;
}

AccountType GetAccountTypeFromString(const std::string& str) {
    auto it = std::find_if(AccountTypeMap.begin(), AccountTypeMap.end(),
        [&str](const auto& pair) {
            return pair.first == str;
        });

    if (it != AccountTypeMap.end()) return it->second;

    return AccountType::UNKNOWN;
}

TransactionDeleteOption GetTransactionDeleteOptionFromString(const std::string& str) {
    auto it = std::find_if(TransactionDeleteOptionsMap.begin(), TransactionDeleteOptionsMap.end(),
        [&str](const auto& pair) {
            return pair.first == str;
        });

    if (it != TransactionDeleteOptionsMap.end()) return it->second;

    return TransactionDeleteOption::UNKNOWN;
}

static std::string_view TrimConfigString(std::string_view sv) {
    constexpr std::string_view whitespace = " \t\r\n";
    size_t start = sv.find_first_not_of(whitespace);
    if (start == std::string_view::npos) return "";
    size_t end = sv.find_last_not_of(whitespace);
    return sv.substr(start, end - start + 1);
}

static int SafeStoi(const std::string& str, int defaultValue = 0) {
    try {
        return std::stoi(str);
    } catch (...) {
        return defaultValue;
    }
}

bool LoadConfigurationFromFile() {
    std::ifstream globalConfigFile("./Configs/global.cmcfg");
    if (!globalConfigFile.is_open()) return false;

    std::string line;
    while (std::getline(globalConfigFile, line)) {
        std::string_view trimmedLine = TrimConfigString(line);

        if (trimmedLine.empty() || trimmedLine[0] == COMMENT_CHAR) continue;
        if (trimmedLine == "END") break;

        const size_t equalPos = trimmedLine.find('=');
        if (equalPos == std::string_view::npos) continue;

        std::string key = std::string(TrimConfigString(trimmedLine.substr(0, equalPos)));
        std::string value = std::string(TrimConfigString(trimmedLine.substr(equalPos + 1)));

        auto parseBoolOrInt = [](const std::string& val) -> bool {
            std::string lowerVal = val;
            std::transform(lowerVal.begin(), lowerVal.end(), lowerVal.begin(), ::tolower);
            if (lowerVal == "true" || lowerVal == "1") return true;
            if (lowerVal == "false" || lowerVal == "0") return false;
            return SafeStoi(val, 0) != 0;
        };

        if (key == "default_currency") {
            globalConfig::default_currency = GetCurrencyFromString(value);
        }
        else if (key == "currency_position") {
            globalConfig::currency_position = (value == "left") ? 1 : 0;
        }
        else if (key == "max_accounts") {
            globalConfig::max_accounts = SafeStoi(value, globalConfig::max_accounts);
        }
        else if (key == "max_account_name_length") {
            globalConfig::max_account_name_length = SafeStoi(value, globalConfig::max_account_name_length);
        }
        else if (key == "allow_negative_balance") {
            globalConfig::allow_negative_balance = parseBoolOrInt(value);
        }
        else if (key == "auto_backups") {
            globalConfig::auto_backups = parseBoolOrInt(value);
        }
        else if (key == "confirm_on_delete") {
            globalConfig::confirm_on_delete = parseBoolOrInt(value);
        }
        else if (key == "max_backups") {
            globalConfig::max_backups = SafeStoi(value, globalConfig::max_backups);
        }
        else if (key == "allow_future_dates") {
            globalConfig::allow_future_dates = parseBoolOrInt(value);
        }
        else if (key == "date_format") {
            globalConfig::date_format = GetDateFromString(value);
        }
        else if (key == "obfuscate_account_files") {
            globalConfig::obfuscate_account_files = parseBoolOrInt(value);
        }
    }

    globalConfigFile.close();
    return true;
}
#include <iostream>
bool SaveConfigurationFile() {
    const std::string configPath = "./Configs/global.cmcfg";
    const std::string tempPath = "./Configs/global_new.cmcfg";

    std::ifstream oldGlobalConfigFile(configPath);
    std::ofstream newGlobalConfigFile(tempPath);

    if (!newGlobalConfigFile.is_open()) {
        std::cout << "Could not open temporary config file for writing.\n";
        return false;
    }

    std::string line;

    if (oldGlobalConfigFile.is_open()) {
        while (std::getline(oldGlobalConfigFile, line)) {
            if (line.empty() || line[0] == COMMENT_CHAR) {
                newGlobalConfigFile << line << '\n';
            } else {
                break;
            }
        }
    }
    newGlobalConfigFile << "default_currency=" << GetStringFromCurrency(globalConfig::default_currency) << '\n';
    newGlobalConfigFile << "currency_position=" << (globalConfig::currency_position == 1 ? "left" : "right") << '\n';
    newGlobalConfigFile << "max_accounts=" << static_cast<int>(globalConfig::max_accounts) << '\n';
    newGlobalConfigFile << "max_account_name_length=" << static_cast<int>(globalConfig::max_account_name_length) << '\n';
    newGlobalConfigFile << "allow_negative_balance=" << (globalConfig::allow_negative_balance ? "true" : "false") << '\n';
    newGlobalConfigFile << "auto_backups=" << (globalConfig::auto_backups ? "true" : "false") << '\n';
    newGlobalConfigFile << "confirm_on_delete=" << (globalConfig::confirm_on_delete ? "true" : "false") << '\n';
    newGlobalConfigFile << "max_backups=" << static_cast<int>(globalConfig::max_backups) << '\n';
    newGlobalConfigFile << "allow_future_dates=" << (globalConfig::allow_future_dates ? "true" : "false") << '\n';
    newGlobalConfigFile << "date_format=" << GetStringFromDate(globalConfig::date_format) << '\n';
    newGlobalConfigFile << "obfuscate_account_files=" << (globalConfig::obfuscate_account_files ? "true" : "false") << '\n';

    if (oldGlobalConfigFile.is_open()) {
        do {
            if (line == "END" || line.find('=') == std::string::npos) {
                newGlobalConfigFile << line << '\n';
            }
        } while (std::getline(oldGlobalConfigFile, line));
    }

    newGlobalConfigFile.close();
    if (oldGlobalConfigFile.is_open()) {
        oldGlobalConfigFile.close();
    }

    try {
        std::filesystem::copy_file(tempPath, configPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempPath);
        return true;
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Could not save updated config file: " << e.what() << '\n';
        return false;
    }
}
