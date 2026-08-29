//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_MONEYTRACKER_H
#define CMONEY_MONEYTRACKER_H
#include <format>
#include <string>
#include <unordered_map>
#include "DateObject.h"
#include "Money.h"
#include "../Headers/Enums.h"
#include "../Headers/Configuration.h"
#include "Transaction.h"
#include <fstream>

#include "../Headers/Obfuscate.h"

namespace std::filesystem {
    class path;
}

constexpr std::string_view ACCOUNT_DIRECTORY_NAME = "Accounts";

struct AccountParams {
    std::string accountName = "No account name";
    std::string accountCategory = "No category";
    std::string accountType = GetStringFromAccountType(AccountType::Checking);
    std::string accountDefaultCurrency = static_cast<std::string>(GetStringFromCurrency(globalConfig::default_currency));
    DateObject accountCreationDate = DateObject::GetCurrentDate();
    double startingBalance = 0;
};

struct AccountHeader {
    std::string accountName;
    DateObject creationDate;
    AccountType accountType;
    std::string accountCategory;
    Currency accountDefaultCurrency;
    double balance;
};

struct TransactionDeleteOptions {
    TransactionDeleteOption deleteOption;
    std::string optionValue;
};
class Account {
private:
    std::string accountName;
    std::string accountCategory;
    std::string accountPath;
    Money balance = {"0"};
    AccountType accountType;
    DateObject accountCreationDate;
    Currency accountDefaultCurrency;

public:
    ~Account() = default;

    Account(const AccountParams& params = {}, bool makeNew = false, bool isObfuscated = false, bool makeObfuscated = false) {
        if (params.accountName.empty() && makeNew == true) return;
        if (makeNew) {
            bool res = (makeObfuscated ? CreateObfuscated(params) : Create(params));
            if (!res) return;
        }
        accountName = params.accountName;
        accountCategory = params.accountCategory;
        accountType = GetAccountTypeFromString(params.accountType);
        accountCreationDate = params.accountCreationDate;
        accountDefaultCurrency = GetCurrencyFromString(params.accountDefaultCurrency);
        balance = {std::to_string(params.startingBalance)};
        if (isObfuscated) accountPath = std::format("./{}/{}.o_cmacc", ACCOUNT_DIRECTORY_NAME, params.accountName);
        else accountPath = std::format("./{}/{}.cmacc", ACCOUNT_DIRECTORY_NAME, params.accountName);
    }

    std::string getAccountCategory() const {return accountCategory;};
    std::string getAccountPath() const {return accountPath;};
    std::string string() {
        std::string result;
        bool isObfuscated = accountPath.ends_with(".o_cmacc");
        std::ifstream file(accountPath, isObfuscated ? std::ios::binary : std::ios::in);
        if (isObfuscated) {
            std::string obfuscatedText(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
            );
            file.close();
            result = transform(obfuscatedText);
        }
        else {
            std::string line;
            while (std::getline(file, line)) {
                result += line + '\n';
            }
        }

        return result;
    }
    AccountType getAccountType() const {return accountType;};
    Currency getAccountDefaultCurrency() const {return accountDefaultCurrency;};
    DateObject getAccountCreationDate() const {return accountCreationDate;};

    std::string getAccountName() const {return accountName;};
    void recalculateBalance();
    double getBalance() const;
    bool ChangeBalance(double newBalance);
    static Account Load(const std::filesystem::path& filePath);
    static Account LoadObfuscated(const std::filesystem::path& filePath);
    static std::vector<Account> GetAllAccounts();

    double CalculateExpenseTransactions() const;
    double CalculateIncomeTransactions() const;

    bool Update(const AccountParams& newParams);
    bool UpdateObfuscated(const AccountParams& newParams);
    bool Save();
    bool SaveObfuscated();
    bool AddTransaction(const Transaction& transaction);
    bool RemoveTransaction(const TransactionDeleteOptions& options, bool stopAtFirst = false);
    bool UpdateTransaction(const Transaction& newTransaction, const TransactionDeleteOptions& option);
    bool Create(const AccountParams& params);
    bool CreateObfuscated(const AccountParams& params);
    bool DeleteFileFromDisk();
    std::unordered_map<int, Transaction> GetTransactionsOfType(const TransactionType& transactionType) const;
    std::unordered_map<int, Transaction> GetTransactions();
};



#endif //CMONEY_MONEYTRACKER_H