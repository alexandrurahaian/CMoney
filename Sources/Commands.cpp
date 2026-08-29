//
// Created by alexa on 19/08/2026.
//
#include "../Headers/Commands.h"
#include "../Headers/Configs.h"
#include "../Headers/Utility.h"
#include "../Classes/Transaction.h"
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
#include <filesystem>
#include <fstream>

#include "../Classes/Account.h"
#include "../Headers/Rates.h"

void ConfigFileSave() {
    bool save = SaveConfigurationFile();
    if (save)
        std::cout << "Successfully saved configuration file!\n";
    else std::cout << "Failed to save configuration file!\n";
};

std::unordered_map<int, std::filesystem::path> GetAccountPaths() {
    std::unordered_map<int, std::filesystem::path> accountPaths;
    int index = 0;

    for (const auto& entry : std::filesystem::directory_iterator(ACCOUNT_DIR_PATH)) {
        if (entry.path().filename().string().ends_with(".cmacc") || entry.path().filename().string().ends_with(".o_cmacc")) {
            accountPaths.emplace(index, entry.path());
            index++;
        }
    }
    return accountPaths;
}

void Add::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    double addAmount = std::clamp(std::stod(args[1]), 0.0, 25000.0);
    tracker->ChangeBalance(tracker->getBalance() + addAmount);
}

std::string Add::getInfo() {
    return " <amount> --> Adds the specified amount to the current balance. (0 <= amount <= 25.000)";
}

void Balance::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    std::cout << "Current balance: " << tracker->getBalance() << std::endl;
}

std::string Balance::getInfo() {
    return  " --> Returns the amount of money currently in the account.";
}

void LoadAccount::execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args) {
    int accountIndex = -1;
    std::string accountName;
    if (args.size() < 2) {
        std::cout << "loadacc - Please specify either a valid index, or a valid account name as a parameter!" << std::endl;
        return;
    }
    if (args[1].find_first_not_of("0123456789") == std::string::npos) // has only digits
        accountIndex = std::stoi(args[1]);
    else
        accountName = args[1];

    int index = 0;

    for (const auto& file : GetAccountPaths()) {
        if ((!accountName.empty() && file.second.filename().string().find(accountName) != std::string::npos) ||
            (accountIndex > -1 && index == accountIndex)) {
            Account loadedAcc = (file.second.filename().string().ends_with(".o_cmacc") ? Account::LoadObfuscated(file.second) : Account::Load(file.second));
            tracker = std::make_unique<Account>(loadedAcc);
            std::cout << "Successfully loaded account: " << tracker->getAccountName() << '\n';
            return;
        }
        index++;
    }

    std::cout << "Could not find account with index or name: " << args[1] << std::endl;
}

std::string LoadAccount::getInfo() {
    return " <account name> / <account file index> --> Loads the specified account by index or name.";
}

void ListAccount::execute(std::vector<std::string> args) {
    std::cout << "**** ACCOUNTS ****" << std::endl;
    for (const auto& pair : GetAccountPaths()) {
        std::cout << "["<<pair.first<<"]: " << pair.second.string() << '\n';
    }
}

std::string ListAccount::getInfo() {
    return " --> Gets all created accounts.";
}

// args:
// <account name> <starting balance> <account type> <account category> <account default currency> <account creation date>

void MakeAccount::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    bool makeObfuscated = globalConfig::obfuscate_account_files;
    if (args.size() < 4) {
        std::cout << "Too few arguments for makeacc.  <account name> <starting balance> <account type> OPTIONAL: <account category> <account default currency> <account creation date> <overwrite_obfuscation_setting -> true/false>-->\nCreates a new account with the specified values.\nAccount creation date is by default the current date. The date should be in the following format, depending on the date format set in the config file: DD-MM-YYYY:hhmmss. Pass - to any optional arguments to use the default value.\nTo overwrite the obfuscation setting, provide either true (to obfuscate) or false as the last argument.\n";
        return;
    }
    size_t argsSize = args.size();
    AccountParams params;
    params.accountName = args[1];
    try {
        params.startingBalance = std::stod(args[2]);
    }
    catch (std::invalid_argument& ex) {
        std::cout << "Please provide a valid number as the starting balance!\n";
        return;
    }
    catch (std::out_of_range& ex) {
        std::cout << "Number too large, please provide a valid number!\n";
        return;
    }
    if (!isValidAccountType(args[3])) {
        std::cout << "Invalid account type provided: " << args[3] << '\n';
        std::cout << "Valid account types: " << GetValidAccountTypes() << '\n';
        return;
    }
    params.accountType = args[3];
    if (argsSize >= 5 && args[4] != "-") {
        params.accountCategory = args[4];
    }
    if (argsSize >= 6 && args[5] != "-") {
        std::transform(args[5].begin(), args[5].end(), args[5].begin(), [](unsigned char c) {
            return std::toupper(c);
        });
        if (!isValidCurrency(args[5])) {
            std::cout << "Invalid currency: " << args[5] << '\n';
            std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
            return;
        }
        params.accountDefaultCurrency = args[5];
    }
    if (argsSize >= 7 && args[6] != "-") {
        params.accountCreationDate = DateObject::GetDateObjectFromString(args[6], globalConfig::date_format);
        std::cout << args[6] << std::endl;
    }
    if (argsSize >= 8) {
        if (args[7] == "true") makeObfuscated = true;
        else if (args[7] == "false") makeObfuscated = false;
        else std::cout << "Invalid boolean value: " << args[7] << " | Defaulting to config setting: obfuscate=" << (makeObfuscated ? "true" : "false") << '\n';
    }

    tracker = std::make_unique<Account>(Account {params, true, makeObfuscated, makeObfuscated});
}

std::string MakeAccount::getInfo() {
    return "  <account name> <starting balance> <account type> OPTIONAL: <account category> <account default currency> <account creation date> <overwrite_obfuscation_setting -> true/false>-->\nCreates a new account with the specified values.\nAccount creation date is by default the current date. The date should be in the following format, depending on the date format set in the config file: DD-MM-YYYY:hhmmss. Pass - to any optional arguments to use the default value.\nTo overwrite the obfuscation setting, provide either true (to obfuscate) or false as the last argument.\n";
}

void DeleteAccount::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    const size_t argsSize = args.size();
    if (argsSize < 2) {
        std::cout << "To little arguments. <account name> or <account index> required.\n";
        return;
    }

    const auto& directory_iterator = std::filesystem::directory_iterator(ACCOUNT_DIR_PATH);
    int accountIndex = -1;
    int index = 0;
    std::string accountName;

    if (args[1].find_first_not_of("0123456789") == std::string::npos) // has only digits
        accountIndex = std::stoi(args[1]);
    else
        accountName = args[1];

    if (globalConfig::confirm_on_delete) {
        char x;
        std::cout << "Are you sure you want to delete the account with the following name or index: " << args[1] << "? (y/n): ";
        std::cin>>x;
        std::cin.ignore();
        if (std::tolower(x) != 'y') {
            std::cout << "Aborted.\n";
            return;
        }
    }

    for (const auto& file : directory_iterator) {
        try {
            std::string rawFileName = file.path().filename().string();
            std::string name = rawFileName.substr(0, rawFileName.length() - 6);
            if ((accountIndex > -1 && index == accountIndex) ||
                (!accountName.empty() && accountName == name)) {
                std::filesystem::remove(file.path());
                tracker.reset();
                std::cout << "Deleted account with index/name: " << (accountIndex > -1 ? std::to_string(accountIndex) : accountName) << '\n';
                return;
            }
        }
        catch (std::filesystem::filesystem_error &e) {
            if (accountIndex > -1) std::cout << "Could not delete file @ index: " << index << " ---> " << e.what() << '\n';
            else if (!accountName.empty())
                std::cout << "Could not delete file " << accountName << " ---> " << e.what() << '\n';
            return;
        }
    }
    std::cout << "Could not find file with index or name " << args[1] << '\n';
}

std::string DeleteAccount::getInfo() {
    return " <account name> / <account index> --> Deletes the .cmacc account file.";
}

void AddTransaction::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    const size_t argsSize = args.size();

    if (argsSize < 4) {
        std::cout << "Too few arguments. Required: <transaction name> <transaction type> <transaction amount>\n";
        return;
    }

    std::string& transactionName = args[1];
    if (transactionName.empty()) {
        std::cout << "Please provide a transaction name.\n";
        return;
    }

    TransactionType transactionType = GetTransactionTypeFromString(args[2]);
    if (transactionType == TransactionType::UNKNOWN) {
        std::cout << "Invalid transaction type: " << args[2] << '\n';
        std::cout << "Valid transaction types: " << GetValidTransactionTypes() << '\n';
        return;
    }

    double transactionAmount;
    try {
        transactionAmount = std::stod(args[3]);
    }
    catch (const std::invalid_argument&) {
        std::cout << "Please provide a valid number as the transaction amount!\n";
        return;
    }
    catch (const std::out_of_range&) {
        std::cout << "Number too large, please provide a valid number!\n";
        return;
    }

    TransactionOptions options;
    options.currency = tracker->getAccountDefaultCurrency();
    options._title = transactionName;
    options._type = transactionType;
    options._amount = transactionAmount;
    options._date = DateObject::GetCurrentDate();

    if (argsSize >= 5) {
        if (!isValidCurrency(args[4])) {
            std::cout << "Invalid currency: " << args[4] << '\n';
            std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
            return;
        }
        options.currency = GetCurrencyFromString(args[4]);
    }

    if (argsSize >= 6) {
        options._date = DateObject::GetDateObjectFromString(args[5], globalConfig::date_format);
        options._date.setDateFormat(Date::DDMMYYYY);
    }

    if (argsSize >= 7) {
        options._comment = args[6];
    }

    if (argsSize >= 8) {
        options._category = args[7];
    }

    Transaction transaction = {options};
    tracker->AddTransaction(transaction);
}

// <transaction name> <transaction type> <transaction amount> OPTIONAL:<transaction currency> <transaction date> <transaction category> <transaction comment>

std::string AddTransaction::getInfo() {
    return " <transaction name> <transaction type> <transaction amount> OPTIONAL:<transaction currency> <transaction date> <transaction category> <transaction comment> --> Creates a new transaction in the account.";
}

void RemoveTransaction::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    const size_t argsSize = args.size();
    if (argsSize < 3) {
        std::cout << "Too few arguments, rtran requires a transaction delete option and a value.\n";
        return;
    }

    if (!isValidTransactionDeleteOption(args[1])) {
        std::cout << "Invalid transaction delete option: " << args[1] << '\n';
        std::cout << "Valid transaction delete options: " << GetValidTransactionDeleteOptions() << '\n';
        return;
    }

    std::string value = args[2];
    bool stopAtFirst = false;
    if (argsSize >= 4) {
        std::string flag = args[3];
        const auto start = flag.find_first_not_of(" \t\r\n");
        if (start != std::string::npos) {
            const auto end = flag.find_last_not_of(" \t\r\n");
            flag = flag.substr(start, end - start + 1);
        } else {
            flag = "";
        }

        if (flag == "true" || flag == "1") {
            stopAtFirst = true;
        } else if (flag == "false" || flag == "0") {
            stopAtFirst = false;
        } else {
            std::cout << "Invalid true or false value: " << flag << ".\nValid: true/1\nfalse/0\n";
            return;
        }
    }

    if (globalConfig::confirm_on_delete) {
        char x;
        std::cout << "Are you sure you wish to delete " << (stopAtFirst ? "the first transaction" : "all transactions") <<
            " which satisfy: " << args[1] << " with the value " << args[2] << "?(y/n): ";
        std::cin>>x;
        std::cin.ignore();
        if (std::tolower(x) == 'n') {
            std::cout << "Aborted.\n";
            return;
        }
    }

    TransactionDeleteOption tDeleteOption = GetTransactionDeleteOptionFromString(args[1]);
    tracker->RemoveTransaction({tDeleteOption, value}, stopAtFirst);
}

std::string RemoveTransaction::getInfo() {
    return " <transaction delete option> <value> <delete only one=true/false/1/0>--> Deletes the transaction(s) that satisfies the deletion requirement.\nInclude true/false or 1/0 if you want to only delete one transaction instead of all.";
}

void ListTransactions::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    const std::unordered_map<int, Transaction>& transactions = tracker->GetTransactions();
    const size_t transactionCount = transactions.size();

    if (transactionCount == 0) {
        std::cout << "No transactions!\n";
        return;
    }

    std::cout << "---------- " << tracker->getAccountName() << " TRANSACTIONS ----------\n";

    for (const auto& [index, transaction] : transactions) {
        std::cout << '[' << index << "]: " << transaction.string() << '\n';
    }

    std::cout << "---------- END " << tracker->getAccountName() << " TRANSACTIONS ----------\n";
}

std::string ListTransactions::getInfo() {
    return " --> Lists all of the transactions of the loaded account.";
}

void UpdateTransaction::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    const size_t argsSize = args.size();

    if (argsSize < 5) {
        std::cout << "Too few arguments. Required: <index> <name> <type> <amount> OPTIONAL:<currency> <date> <comment> <category>\n";
        std::cout << "Use '-' for any field to keep its existing value.\n";
        return;
    }

    int index;
    try {
        index = std::stoi(args[1]);
    }
    catch (const std::invalid_argument&) {
        std::cout << "Invalid index: " << args[1] << " | Please provide a valid integer index.\n";
        return;
    }
    catch (const std::out_of_range&) {
        std::cout << "Index out of range: " << args[1] << '\n';
        return;
    }

    std::unordered_map<int, Transaction> oldTransactions = tracker->GetTransactions();
    auto it = oldTransactions.find(index);
    if (it == oldTransactions.end()) {
        std::cout << "Transaction with index " << index << " not found!\n";
        return;
    }
    const Transaction& oldTransaction = it->second;

    TransactionOptions options;

    options._title = (args[2] == "-" ? oldTransaction.getTransactionTitle() : args[2]);

    if (args[3] == "-") {
        options._type = oldTransaction.getTransactionType();
    } else {
        options._type = GetTransactionTypeFromString(args[3]);
        if (options._type == TransactionType::UNKNOWN) {
            std::cout << "Invalid transaction type: " << args[3] << '\n';
            std::cout << "Valid transaction types: " << GetValidTransactionTypes() << '\n';
            return;
        }
    }

    if (args[4] == "-") {
        options._amount = oldTransaction.getTransactionAmount();
    } else {
        try {
            options._amount = std::stod(args[4]);
        }
        catch (const std::invalid_argument&) {
            std::cout << "Please provide a valid number as the transaction amount!\n";
            return;
        }
        catch (const std::out_of_range&) {
            std::cout << "Number too large, please provide a valid number!\n";
            return;
        }
    }

    if (argsSize >= 6 && args[5] != "-") {
        if (!isValidCurrency(args[5])) {
            std::cout << "Invalid currency: " << args[5] << '\n';
            std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
            return;
        }
        options.currency = GetCurrencyFromString(args[5]);
    } else {
        options.currency = oldTransaction.getTransactionCurrency();
    }

    if (argsSize >= 7 && args[6] != "-") {
        options._date = DateObject::GetDateObjectFromString(args[6], globalConfig::date_format);
        options._date.setDateFormat(Date::DDMMYYYY);
    } else {
        options._date = oldTransaction.getTransactionDate();
    }

    if (argsSize >= 8 && args[7] != "-") {
        options._comment = args[7];
    } else {
        options._comment = oldTransaction.getTransactionComment();
    }

    if (argsSize >= 9 && args[8] != "-") {
        options._category = args[8];
    } else {
        options._category = oldTransaction.getTransactionCategory();
    }

    bool result = tracker->UpdateTransaction(Transaction{options}, {TransactionDeleteOption::TransactionIndex, args[1]});
    if (!result) {
        std::cout << "Failed to update transaction!\n";
    } else {
        std::cout << "Successfully updated transaction #" << index << "!\n";
    }
}

std::string UpdateTransaction::getInfo() {
    return " <transaction index> <new transaction parameters>";
}

void UpdateAccount::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    const size_t argSize = args.size();
    AccountParams newParams;
    newParams.accountCategory = tracker->getAccountCategory();
    newParams.accountCreationDate = tracker->getAccountCreationDate();
    newParams.accountDefaultCurrency = GetStringFromCurrency(tracker->getAccountDefaultCurrency());
    newParams.accountType = GetStringFromAccountType(tracker->getAccountType());
    newParams.accountName = tracker->getAccountName();
    newParams.startingBalance = tracker->getBalance();

    if (argSize >= 2 && args[1] != "-") newParams.accountName = args[1];
    if (argSize >= 3 && args[2] != "-") {
        if (!isValidCurrency(args[2])) {
            std::cout << "Invalid currency: " << args[2] << '\n';
            std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
            return;
        }
        newParams.accountDefaultCurrency = args[2];
    }
    if (argSize >= 4 && args[3] != "-") newParams.accountCategory = args[3];
    if (argSize >= 5 && args[4] != "-") {
        if (!isValidAccountType(args[4])) {
            std::cout << "Invalid account type: " << args[4] << '\n';
            std::cout << "Valid account types: " << GetValidAccountTypes() << '\n';
            return;
        }
        newParams.accountType = args[4];
    }
    if (argSize >= 6 && args[5] != "-") {
        if (!DateObject::IsValidDateObject(args[5], globalConfig::date_format)) {
            std::cout << "Invalid date: " << args[5] << " | Specified date format: " << GetStringFromDate(globalConfig::date_format) << '\n';
            return;
        }
        newParams.accountCreationDate = DateObject::GetDateObjectFromString(args[5], globalConfig::date_format);
        newParams.accountCreationDate.setDateFormat(Date::DDMMYYYY);
    }

    // Fixed ternary parenthesis evaluation bug!
    bool isObfuscated = tracker->getAccountPath().ends_with(".o_cmacc");
    bool updateResult = isObfuscated ? tracker->UpdateObfuscated(newParams) : tracker->Update(newParams);

    if (updateResult)
        std::cout << "Successfully updated account!\n";
    else
        std::cout << "Account update failed!\n";
}

std::string UpdateAccount::getInfo() {
    return " <new account name> <new default currency> <new category> <new account type> <new creation date>. Updates the currently loaded account's header. To skip arguments, pass -. Ex: updateacc - x x x --> keeps the old account name.";
}

void UnloadAccount::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    if (!tracker) {
        std::cout << "No account is currently loaded! Please load an account first before running unloadacc!\n";
        return;
    }
    char x;
    std::cout << "Are you sure you wish to unload the currently loaded account? (" << tracker->getAccountName() << ")? (y/n):";
    std::cin>>x;
    std::cin.ignore();
    if (std::tolower(x) == 'y') {
        bool saveRes = (tracker->getAccountPath().ends_with(".o_cmacc") ? tracker->SaveObfuscated() : tracker->Save());
        if (!saveRes) {
            std::cout << "Could not save account! Exiting app now may cause unsaved changes!";
            return;
        }
        tracker.reset();
        std::cout << "Successfully unloaded account from memory!\n";
    } else std::cout << "Aborted.\n";
}

std::string UnloadAccount::getInfo() {
    return " --> Unloads the currently loaded account.";
}

void ChangeDateFormat::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments. Please provide a new date format.\n";
        return;
    }

    if (!isValidDateFormat(args[1])) {
        std::cout << "Invalid date format provided: " << args[1] << '\n';
        std::cout << "Valid date formats: " << GetValidDateFormats() << '\n';
        return;
    }

    const Date newDateFormat = GetDateFromString(args[1]);

    globalConfig::date_format = newDateFormat;
    bool gSaveRes = SaveConfigurationFile();
    if (gSaveRes)
        std::cout << "Successfully saved updated configuration file!\n";
    else std::cout << "Failed to save updated configuration file!\n";
}

std::string ChangeDateFormat::getInfo() {
    return " <new_date_format>--> Changes the date format that CMoney will use when working with dates.";
}

void ChangeMaxAccounts::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments, changemaxaccs requires the new number of maximum accounts, or 0 for infinite.\n";
        return;
    }

    unsigned int amount;
    try {
        amount = std::stoi(args[1]);
    }
    catch (...) {
        std::cout << "Invalid number provided. Number must be a valid unsigned integer (>=0)\n";
        return;
    }

    globalConfig::max_accounts = amount;
    ConfigFileSave();
}

std::string ChangeMaxAccounts::getInfo() {
    return " <new number of max accounts> --> Changes the maximum allowed numbers of accounts. Set to 0 to allow infinite.";
}

void ChangeDefaultCurrency::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments. Provide a new default currency.\n";
        return;
    }

    if (!isValidCurrency(args[1])) {
        std::cout << "Invalid currency: " << args[1];
        std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
        return;
    }

    globalConfig::default_currency = GetCurrencyFromString(args[1]);
    ConfigFileSave();
}

std::string ChangeDefaultCurrency::getInfo() {
    return " <new currency uppercase> --> Changes the default currency. Currency must be a valid currency typed in uppercase letters. (Ex: euro -> EUR).";
}

void ChangeCurrencyPosition::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments. Please input either left/right.\n";
        return;
    }

    if (args[1] != "left" && args[1] != "right") {
        std::cout << "Invalid currency position: " << args[1] << '\n';
        std::cout << "Valid currency positions: left, right\n";
        return;
    }

    globalConfig::currency_position = (args[1] == "left" ? 1 : 0);
    ConfigFileSave();
}

std::string ChangeCurrencyPosition::getInfo() {
    return " <new currency position (left/right)> --> Changes the currency position.";
}

void ChangeAccountNameLengthMax::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments. Please provide a new maximum account name length.\n";
        return;
    }
    int max;
    try {
        max = std::stoi(args[1]);
    }
    catch (...) {
        std::cout << "Invalid max length: " << args[1]<<'\n';
        std::cout << "Please input a valid integer.\n";
        return;
    }

    if (max > 255) {
        std::cout << max << " > 255. Maximum account name length will be 255.\n";
        max = 255;
    }

    globalConfig::max_account_name_length = max;
    ConfigFileSave();
}

std::string ChangeAccountNameLengthMax::getInfo() {
    return " <new max account name length> --> Changes the maximum allowed length of an account name. (Set to 0 for infinite)";
}

void ChangeAllowNegativeBalance::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments. Please provide true or false.\n";
        return;
    }

    if (args[1] != "true" && args[1] != "false") {
        std::cout << "Invalid argument: " << args[1] << '\n';
        std::cout << "Please provide either true or false.\n";
        return;
    }

    globalConfig::allow_negative_balance = (args[1] == "true");
    ConfigFileSave();
}

std::string ChangeAllowNegativeBalance::getInfo() {
    return " <true/false> --> Allows/disallows account balances from going negative (negative balances will be clamped at 0).";
}

void ChangeAutoBackups::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arugments. Please specify either true or false.\n";
        return;
    }

    if (args[1] != "true" && args[1] != "false") {
        std::cout << "Unknown option: " << args[1] << '\n';
        std::cout << "Please provide either true or false.\n";
        return;
    }

    globalConfig::auto_backups = (args[1] == "true");
    ConfigFileSave();
}

std::string ChangeAutoBackups::getInfo() {
    return " <true/false> --> Enables/disables automatic creation of account backups.";
}

void ChangeConfirmOnDelete::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arugments. Please specify either true or false.\n";
        return;
    }

    if (args[1] != "true" && args[1] != "false") {
        std::cout << "Unknown option: " << args[1] << '\n';
        std::cout << "Please provide either true or false.\n";
        return;
    }

    globalConfig::confirm_on_delete = (args[1] == "true");
    ConfigFileSave();
}

std::string ChangeConfirmOnDelete::getInfo() {
    return " <true/false> --> Enables/disables displaying of confirmation before deleting accounts/transactions.";
}

void ChangeFutureDates::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arugments. Please specify either true or false.\n";
        return;
    }

    if (args[1] != "true" && args[1] != "false") {
        std::cout << "Unknown option: " << args[1] << '\n';
        std::cout << "Please provide either true or false.\n";
        return;
    }

    globalConfig::allow_future_dates = (args[1] == "true");
    ConfigFileSave();
}

std::string ChangeFutureDates::getInfo() {
    return " <true/false> --> Allows/disallows future dates for transactions.";
}

void ChangeMaxBackups::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arugments. Please specify a new integer number.\n";
        return;
    }

    int max;
    try {
        max = std::stoi(args[1]);
        if (max < 0) {
            std::cout << args[1] << " smaller than 0 (invalid). Provide an integer >= 0.\n";
            return;
        }
    }
    catch (...) {
        std::cout << args[1] << " is not a valid integer number. Please provide a number >= 0.\n";
        return;
    }

    globalConfig::max_backups = max;
    ConfigFileSave();
}

std::string ChangeMaxBackups::getInfo() {
    return " <new max backups number> --> Sets the maximum number of backups before beginning deletion of oldest backup.";
}

void ChangeObfuscate::execute(std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arugments. Please specify either true or false.\n";
        return;
    }

    if (args[1] != "true" && args[1] != "false") {
        std::cout << "Unknown option: " << args[1] << '\n';
        std::cout << "Please provide either true or false.\n";
        return;
    }

    globalConfig::obfuscate_account_files = (args[1] == "true");
    ConfigFileSave();
}

std::string ChangeObfuscate::getInfo() {
    return " <true/false> --> Enables automatic account file obfuscation.";
}

void ObfuscateLoadedAcc::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    tracker->SaveObfuscated();
    std::cout << "Obfuscated: " << tracker->getAccountPath() << '\n';
}

std::string ObfuscateLoadedAcc::getInfo() {
    return " --> Obfuscates the currently loaded account's .cmacc file.";
}

void DeobfuscateLoadedAcc::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    if (tracker->getAccountPath().ends_with(".cmacc")) {
        std::cout << tracker->getAccountPath() << " is already unobfuscated!\n";
        return;
    }
    tracker->Save();
    std::cout << "Deobfuscated " << tracker->getAccountPath() << '\n';
}

std::string DeobfuscateLoadedAcc::getInfo() {
    return " --> Debfuscates the currently loaded account's .o_cmacc file.";
}

void LoadFile::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    std::cout << tracker->string();
}

std::string LoadFile::getInfo() {
    return " --> Displays the raw contents of the account file.";
}
void ConvertTransactionAmount::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    if (args.size() < 3) {
        std::cout << "Too few arguments: expected transaction index and the currency to convert to.\n";
        return;
    }
    std::unordered_map<int, Transaction> transactions = tracker->GetTransactions();
    if (transactions.size() == 0) {
        std::cout << "No transactions found in " << tracker->getAccountName() << " --> Nothing to convert.\n";
        return;
    }
    int transactionIndex = -1;
    try {
        transactionIndex = std::stoi(args[1]);
    }
    catch (...) {
        std::cout << "Invalid integer: " << transactionIndex << " | Please provide a valid integer value.\n";
        return;
    }
    if (!isValidCurrency(args[2])) {
        std::cout << "Invalid currency: " << args[2] << '\n';
        std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
        return;
    }

    Transaction& targetTransaction = transactions.at(transactionIndex);

    const Currency transactionCurrency = targetTransaction.getTransactionCurrency();
    Currency newCurrency = GetCurrencyFromString(args[2]);
    const double transactionAmount = targetTransaction.getTransactionAmount();
    targetTransaction.changeTransactionAmount(GetConvertedRate(transactionCurrency, newCurrency, transactionAmount), newCurrency);

    bool res = tracker->UpdateTransaction(targetTransaction, {TransactionDeleteOption::TransactionIndex, std::to_string(transactionIndex)});
    if (!res) std::cout << std::fixed << std::setprecision(2) << "Failed to update transaction amount from: " << transactionAmount << ' ' << GetStringFromCurrency(transactionCurrency) << " to " << targetTransaction.getTransactionAmount() << " " << GetStringFromCurrency(newCurrency) << '\n';
    else std::cout << std::fixed << std::setprecision(2) << "Successfully updated transaction amount from: " << transactionAmount << ' ' << GetStringFromCurrency(transactionCurrency) << " to " << targetTransaction.getTransactionAmount() << " " << GetStringFromCurrency(newCurrency) << '\n';
}

std::string ConvertTransactionAmount::getInfo() {
    return " <transaction index> <new_currency> --> Converts the transaction amount into the new currency.";
}

void ConvertWholeAccount::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    if (args.size() < 2) {
        std::cout << "Too few arguments, expected new currency name.\n";
        return;
    }
    if (!isValidCurrency(args[1])) {
        std::cout << "Invalid currency: " << args[1] << '\n';
        std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
        return;
    }

    AccountParams newParams;
    newParams.accountCategory = tracker->getAccountCategory();
    newParams.accountCreationDate = tracker->getAccountCreationDate();
    newParams.accountName = tracker->getAccountName();
    newParams.accountType = GetStringFromAccountType(tracker->getAccountType());
    newParams.accountDefaultCurrency = GetStringFromCurrency(tracker->getAccountDefaultCurrency());
    Currency newCurrency = GetCurrencyFromString(args[1]);
    for (auto& transaction : tracker->GetTransactions()) {
        transaction.second.changeTransactionAmount(GetConvertedRate(transaction.second.getTransactionCurrency(), newCurrency, transaction.second.getTransactionAmount()), newCurrency);
        bool res = tracker->UpdateTransaction(transaction.second, {TransactionDeleteOption::TransactionIndex, std::to_string(transaction.first)});
        if (!res) std::cout << "Failed to convert amount of transaction @ index: " << transaction.first << '\n';
    }

    if (args.size() >= 3 && args[2] == "-d") {
        newParams.accountDefaultCurrency = args[1];
    }
    newParams.startingBalance = GetConvertedRate(tracker->getAccountDefaultCurrency(), GetCurrencyFromString(newParams.accountDefaultCurrency), tracker->getBalance());

    bool res = (tracker->getAccountPath().ends_with(".o_cmacc") ? tracker->UpdateObfuscated(newParams) : tracker->Update(newParams));
    if (res) std::cout << "Successfully converted " << tracker->getAccountName() << " to new currency: " << args[1] << '\n';
    else std::cout << "Failed to convert " << tracker->getAccountName() << " to new currency: " << args[1] << '\n';
}

std::string ConvertWholeAccount::getInfo() {
    return " <new currency name> OPTIONAL: -d (include to change default currency) --> Converts the whole account (account balance and all transactions, along with the default currency if the -d flag was set.) into the new currency.";
}

void GetNetWorth::execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args) {
    Currency netWorthCurrency;
    if (args.size() < 2) {
        std::cout << "No currency specified, using default: " << GetStringFromCurrency(globalConfig::default_currency);
        netWorthCurrency = globalConfig::default_currency;
    }

    if (args.size() >= 2 && !isValidCurrency(args[1])) {
        std::cout << "Invalid currency: " << args[1] << '\n';
        std::cout << "Valid currencies: " << GetValidCurrencies() << '\n';
        return;
    }
    else if (args.size() >= 2 && isValidCurrency(args[1]))
        netWorthCurrency = GetCurrencyFromString(args[1]);

    Money netWorth = 0.0;
    for (const auto& account : Account::GetAllAccounts()) {
        Money toAdd = account.getBalance();
        if (GetStringFromCurrency(account.getAccountDefaultCurrency()) != GetStringFromCurrency(netWorthCurrency))
            toAdd = GetConvertedRate(account.getAccountDefaultCurrency(), netWorthCurrency, toAdd.toDouble());
        netWorth += toAdd;
    }
    std::cout << std::fixed << std::setprecision(2) << "Calculated net worth: " << netWorth.toDouble() << " " << GetStringFromCurrency(netWorthCurrency) << '\n';
}

std::string GetNetWorth::getInfo() {
    return " <net worth currency> --> Calculates your net worth by adding the balance of all accounts.";
}
