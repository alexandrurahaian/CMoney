//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_CONFIGS_H
#define CMONEY_CONFIGS_H
#include "../Headers/Enums.h"

constexpr static std::string_view ACCOUNT_DIR_PATH = "./Accounts";
inline static bool USED_DEFAULT_RATES = false;

struct globalConfig {
    inline static uint8_t max_accounts = 10;
    inline static uint8_t currency_position = 1; // 1 -> left, 0 -> right
    inline static uint8_t max_account_name_length = 32;
    inline static uint8_t max_backups = 5;

    inline static bool allow_negative_balance = true;
    inline static bool auto_backups = true;
    inline static bool confirm_on_delete = true;
    inline static bool allow_future_dates=false;
    inline static bool obfuscate_account_files=false;

    inline static Currency default_currency = Currency::USD;
    inline static Date date_format = Date::DDMMYYYY;
};


#endif //CMONEY_CONFIGS_H
