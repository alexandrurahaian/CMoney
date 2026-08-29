//
// Created by alexa on 19/08/2026.
//

#include "Account.h"

#include <filesystem>

#include "../Headers/Configuration.h"
#include "Transaction.h"
#include "Money.h"
#include <unordered_map>
#include <fstream>
#include <iostream>
#include <optional>

#include "../Headers/Obfuscate.h"

bool WriteAccountHeaderInformation(std::ofstream& file, const AccountParams& params, bool obfuscate = false, std::string* obfStr = nullptr) {

    if (obfuscate) {
        *obfStr += "************************************************************************************************************************************************************************************\n";
        *obfStr += ("** NAME: " + params.accountName + " **\n");
        *obfStr += ("** CREATION DATE: " + params.accountCreationDate.AsString(true)) + " **\n";
        *obfStr += ("** ACCOUNT TYPE: " + params.accountType + " **\n");
        *obfStr += ("** CATEGORY: " + params.accountCategory + " **\n");
        *obfStr += ("** DEFAULT CURRENCY: " + params.accountDefaultCurrency + " **\n");
        *obfStr += ("** BALANCE: " + std::to_string(Money(params.startingBalance).toDouble()) + " **\n");
        *obfStr += ("************************************************************************************************************************************************************************************\n");
        return true;
    }

    file << "************************************************************************************************************************************************************************************" << '\n';
    file << "** NAME: " << params.accountName << " **" << '\n';
    file << "** CREATION DATE: " << params.accountCreationDate.AsString(true) << " **" << '\n';
    file << "** ACCOUNT TYPE: " << params.accountType << " **" << '\n';
    file << "** CATEGORY: " << params.accountCategory << " **" << '\n';
    file << "** DEFAULT CURRENCY: " << params.accountDefaultCurrency << " **" << '\n';
    file << "** BALANCE: " << Money(params.startingBalance).toDouble() << " **" << '\n';
    file << "************************************************************************************************************************************************************************************" << '\n';

    return true;
}

Transaction GetTransactionFromLine(const std::string& line, const Currency& accDefaultCurrency) {
    TransactionOptions options;
    if (line.find('[') == std::string::npos) {
        return {options};
    }

    size_t pos1 = line.find('[');
    size_t pos2 = line.find(']');
    std::string stringDate = line.substr(pos1 + 1, pos2 - pos1 - 1);
    DateObject dateObject = DateObject::GetDateObjectFromString(stringDate, Date::DDMMYYYY);

    std::string checkStr;
    TransactionType transactionType = TransactionType::UNKNOWN;
    Currency transactionCurrency = accDefaultCurrency;
    double transactionAmount = 0.0;

    if (line.find("<<<-->>") != std::string::npos) {
        checkStr = "<<<-->>";
        transactionType = TransactionType::OutTransfer;
    } else if (line.find("<<-->>>") != std::string::npos) {
        checkStr = "<<-->>>";
        transactionType = TransactionType::InTransfer;
    } else if (line.find("-->>") != std::string::npos) {
        checkStr = "-->>";
        transactionType = TransactionType::Income;
    } else if (line.find("<<--") != std::string::npos) {
        checkStr = "<<--";
        transactionType = TransactionType::Expense;
    }
    if (!checkStr.empty()) {
        size_t arrowPos = line.find(checkStr);
        size_t beginPos = arrowPos + checkStr.length();
        beginPos = line.find_first_not_of(" \t\xA0", beginPos);

        size_t spacePos = line.find(' ', beginPos);
        std::string amAsStr = line.substr(beginPos, spacePos - beginPos);
        transactionAmount = Money::GetCorrectDouble(amAsStr);

        size_t nextPipe = line.find('|', spacePos);
        size_t currStart = line.find_first_not_of(' ', spacePos);
        size_t currEnd = line.find_last_not_of(" |", nextPipe);

        std::string currencyString = line.substr(currStart, currEnd - currStart + 1);
        transactionCurrency = GetCurrencyFromString(currencyString);
    }

    size_t firstPipe = line.find('|');
    size_t triplePipe = line.find("|||");

    std::string titleAndComment = line.substr(firstPipe + 1, triplePipe - (firstPipe + 1));

    size_t start = titleAndComment.find_first_not_of(" \t");
    size_t end = titleAndComment.find_last_not_of(" \t");
    if (start != std::string::npos) {
        titleAndComment = titleAndComment.substr(start, end - start + 1);
    }

    std::string transactionTitle = titleAndComment;
    std::string transactionComment;

    size_t commaPos = titleAndComment.find(',');
    if (commaPos != std::string::npos) {
        transactionTitle = titleAndComment.substr(0, commaPos);
        transactionComment = titleAndComment.substr(commaPos + 1);

        size_t cStart = transactionComment.find_first_not_of(" \t");
        size_t cEnd = transactionComment.find_last_not_of(" \t");
        if (cStart != std::string::npos) {
            transactionComment = transactionComment.substr(cStart, cEnd - cStart + 1);
        } else {
            transactionComment = "";
        }
    }

    size_t catStart = line.find_first_not_of(" \t", triplePipe + 3);
    std::string transactionCategory = (catStart != std::string::npos) ? line.substr(catStart) : "";

    size_t catEnd = transactionCategory.find_last_not_of(" \t\r\n");
    if (catEnd != std::string::npos) {
        transactionCategory = transactionCategory.substr(0, catEnd + 1);
    }
    options._type = transactionType;
    options._date = dateObject;
    options._amount = transactionAmount;
    options._title = transactionTitle;
    options._category = transactionCategory;
    options.currency = transactionCurrency;
    options._comment = (transactionComment.empty() ? "<no comment>" : transactionComment);
    return {options};
}

bool Account::Create(const AccountParams& params) {
    const std::string accDirPath = std::format("./{}", ACCOUNT_DIRECTORY_NAME);
    const bool accFolderExists = std::filesystem::is_directory(accDirPath);
    if (!accFolderExists) std::filesystem::create_directories(accDirPath);
    std::string accFile = std::format("{}/{}.cmacc", accDirPath, params.accountName);
    if (std::filesystem::is_regular_file(accFile)) return false;

    std::ofstream accountFile(accFile);
    if (!accountFile.is_open()) return false;
    const bool headerRes = WriteAccountHeaderInformation(accountFile, params, NULL);
    if (!headerRes) {
        try {
            accountFile.close();
            std::filesystem::remove(accDirPath);
        }
        catch (std::filesystem::filesystem_error& e) {
            std::cout << "AccountCreator exception when attempting to remove file after account header WRITE failure: " << e.what() << '\n';
        }
        return false;
    } else return false;
    std::cout << "Created a new account: " << params.accountName << std:: endl;
    return true;
}

bool Account::CreateObfuscated(const AccountParams& params) {
    const std::string accDirPath = std::format("./{}", ACCOUNT_DIRECTORY_NAME);
    const bool accFolderExists = std::filesystem::is_directory(accDirPath);
    if (!accFolderExists) std::filesystem::create_directories(accDirPath);
    std::string accFile = std::format("{}/{}.o_cmacc", accDirPath, params.accountName);
    if (std::filesystem::is_regular_file(accFile)) return false;

    std::ofstream file(accFile, std::ios::binary);
    if (!file.is_open()) return false;

    std::string accountText;
    WriteAccountHeaderInformation(file, params, true, &accountText);
    accountText = transform(accountText);
    file.write(accountText.data(), static_cast<std::streamsize>(accountText.size()));
    file.close();
    return true;
}

bool Account::DeleteFileFromDisk() {
    std::string accountFilePath = (accountPath.ends_with(".o_cmacc") ?  std::format("./{}/{}.o_cmacc", ACCOUNT_DIRECTORY_NAME, accountName) :  std::format("./{}/{}.cmacc", ACCOUNT_DIRECTORY_NAME, accountName));
    if (!std::filesystem::is_regular_file(accountFilePath))
        return false;
    try {
        std::filesystem::remove(accountFilePath);
        return true;
    }
    catch (std::filesystem::filesystem_error &e) {
        std::cout << "Failed to delete account: " << accountName << " @ path " << accountFilePath << " ---> " << e.what() << '\n';
        return false;
    }
}

bool Account::ChangeBalance(const double newBalance) {
    balance.SetValue(newBalance);
    return true;
}
double Account::getBalance() const {
    return balance.toDouble();
}

bool Account::AddTransaction(const Transaction &transaction) {
    bool isObfuscated = accountPath.ends_with(".o_cmacc");
    if (!isObfuscated) {
        std::ofstream accountFile(accountPath, std::ios::app);
        if (!accountFile.is_open()) return false;

        accountFile << transaction.string(Date::DDMMYYYY) << '\n';
        accountFile.close();
        return true;
    }

    std::ifstream inFile(accountPath, std::ios::binary);
    if (!inFile.is_open()) {
        std::cout << "Error: Could not open account file: " << accountPath << '\n';
        return false;
    }

    std::string obfuscatedContent{
        std::istreambuf_iterator<char>(inFile),
        std::istreambuf_iterator<char>()
    };
    inFile.close();

    std::string clearText = transform(obfuscatedContent);

    if (!clearText.empty() && clearText.back() != '\n') {
        clearText += '\n';
    }

    clearText += transaction.string(Date::DDMMYYYY) + '\n';

    std::string newObfuscatedContent = transform(clearText);

    std::string tempFilePath = std::format("{}/new_{}.o_cmacc", ACCOUNT_DIR_PATH, accountName);
    std::ofstream outFile(tempFilePath, std::ios::binary);
    if (!outFile.is_open()) {
        std::cout << "Error: Could not open temp file (" << tempFilePath << ")\n";
        return false;
    }

    outFile.write(newObfuscatedContent.data(), newObfuscatedContent.size());
    outFile.close();

    try {
        std::filesystem::copy_file(tempFilePath, accountPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Failed to update account file: " << e.what() << '\n';
        return false;
    }

    return true;
}

bool Account::RemoveTransaction(const TransactionDeleteOptions& option, bool stopAtFirst) {
    if (option.deleteOption == TransactionDeleteOption::UNKNOWN) return false;

    bool isObfuscated = accountPath.ends_with(".o_cmacc");
    std::ifstream oldAccountFile(
        accountPath,
        isObfuscated ? std::ios::binary : std::ios::in
    );

    if (!oldAccountFile.is_open()) {
        std::cout << "Could not open original account file! (" << accountPath << ")\n";
        return false;
    }

    std::string tempFilePath = isObfuscated
        ? std::format("./{}/new_{}.o_cmacc", ACCOUNT_DIRECTORY_NAME, accountName)
        : std::format("./{}/new_{}.cmacc", ACCOUNT_DIRECTORY_NAME, accountName);

    std::ofstream newAccountFile(
        tempFilePath,
        isObfuscated ? std::ios::binary : std::ios::out
    );

    if (!newAccountFile.is_open()) {
        oldAccountFile.close();
        std::cout << "Could not open new account file! (" << tempFilePath << ")\n";
        return false;
    }

    std::stringstream ss;

    if (isObfuscated) {
        std::string obfuscatedContent{
            std::istreambuf_iterator<char>(oldAccountFile),
            std::istreambuf_iterator<char>()
        };
        oldAccountFile.close();

        std::string clearText = transform(obfuscatedContent);
        ss.str(clearText);
    }

    std::istream& inputSource = isObfuscated ? static_cast<std::istream&>(ss) : static_cast<std::istream&>(oldAccountFile);

    int transactionIndex = 0;
    int deletedTransactions = 0;
    bool hasDeletedOne = false;
    std::string line;
    std::string obfuscatedOutputBuffer;

    while (std::getline(inputSource, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);
        if (transaction.getTransactionType() == TransactionType::UNKNOWN) {
            if (isObfuscated) obfuscatedOutputBuffer += line + '\n';
            else newAccountFile << line << '\n';
            continue;
        }

        bool shouldDelete = false;

        if (!stopAtFirst || !hasDeletedOne) {
            switch (option.deleteOption) {
                case TransactionDeleteOption::TransactionName: {
                    if (transaction.getTransactionTitle() == option.optionValue) shouldDelete = true;
                    break;
                }
                case TransactionDeleteOption::AfterDate:
                case TransactionDeleteOption::ExactDate:
                case TransactionDeleteOption::BeforeDate: {
                    const DateObject lineDate = transaction.getTransactionDate();
                    const DateObject targetDate = DateObject::GetDateObjectFromString(option.optionValue, Date::DDMMYYYY);

                    int cmp = targetDate.CompareDate(lineDate);
                    if (option.deleteOption == TransactionDeleteOption::AfterDate && cmp == -1) shouldDelete = true;
                    else if (option.deleteOption == TransactionDeleteOption::BeforeDate && cmp == 1) shouldDelete = true;
                    else if (option.deleteOption == TransactionDeleteOption::ExactDate && cmp == 0) shouldDelete = true;
                    break;
                }
                case TransactionDeleteOption::BelowBalanceAmount:
                case TransactionDeleteOption::AboveBalanceAmount:
                case TransactionDeleteOption::ExactBalanceAmount: {
                    double transactionAmount = transaction.getTransactionAmount();
                    double targetAmount = std::stod(option.optionValue);

                    if (option.deleteOption == TransactionDeleteOption::ExactBalanceAmount && transactionAmount == targetAmount) shouldDelete = true;
                    else if (option.deleteOption == TransactionDeleteOption::AboveBalanceAmount && transactionAmount > targetAmount) shouldDelete = true;
                    else if (option.deleteOption == TransactionDeleteOption::BelowBalanceAmount && transactionAmount < targetAmount) shouldDelete = true;
                    break;
                }
                case TransactionDeleteOption::TransactionType: {
                    TransactionType transactionType = transaction.getTransactionType();
                    if ((transactionType == TransactionType::Expense && option.optionValue == "expense") ||
                        (transactionType == TransactionType::Income && option.optionValue == "income") ||
                        (transactionType == TransactionType::InTransfer && option.optionValue == "in_transfer") ||
                        (transactionType == TransactionType::OutTransfer && option.optionValue == "out_transfer")) {
                        shouldDelete = true;
                    }
                    break;
                }
                case TransactionDeleteOption::TransactionIndex: {
                    try {
                        int targetIndex = std::stoi(option.optionValue);
                        if (transactionIndex == targetIndex) shouldDelete = true;
                    }
                    catch (const std::invalid_argument &e) {
                        std::cout << "Invalid index specified: " << option.optionValue << " | " << e.what() << '\n';
                    }
                    break;
                }
            }
            transactionIndex++;
        }

        if (shouldDelete) {
            hasDeletedOne = true;
            deletedTransactions++;
        } else {
            if (isObfuscated) obfuscatedOutputBuffer += line + '\n';
            else newAccountFile << line << '\n';
        }
    }

    if (oldAccountFile.is_open()) oldAccountFile.close();

    if (isObfuscated) {
        std::string newObfuscatedContent = transform(obfuscatedOutputBuffer);
        newAccountFile.write(newObfuscatedContent.data(), newObfuscatedContent.size());
    }
    newAccountFile.close();

    try {
        std::filesystem::copy_file(tempFilePath, accountPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Could not remove transaction --> " << e.what() << '\n';
        return false;
    }

    std::cout << "Removed " << deletedTransactions << " transactions.\n";
    return true;
}

/*
bool Account::RemoveTransaction(const TransactionDeleteOptions& option, bool stopAtFirst) {
    bool isObfuscated = accountPath.ends_with(".o_cmacc");
    if (option.deleteOption == TransactionDeleteOption::UNKNOWN) return false;
    int transactionIndex = 0, deletedTransactions = 0;
    std::string tempFilePath = isObfuscated ? std::format("./{}/new_{}.o_cmacc", ACCOUNT_DIRECTORY_NAME, accountName) : std::format("./{}/new_{}.cmacc", ACCOUNT_DIRECTORY_NAME, accountName);
    std::ifstream oldAccountFile(accountPath);

    if (!oldAccountFile.is_open()) {
        std::filesystem::remove(tempFilePath);
        std::cout << "Could not open original account file for updating! (" << accountPath << ")\n";
        return false;
    }

    std::ofstream newAccountFile(tempFilePath);
    if (!newAccountFile.is_open()) {
        std::cout << "Could not open new account file for updating! (" << tempFilePath << ")\n";
        return false;
    }

    std::string line;
    std::stringstream ss;
    bool hasDeletedOne = false;

    if (isObfuscated) {
        std::string obfuscatedContent{
            std::istreambuf_iterator<char>(oldAccountFile),
            std::istreambuf_iterator<char>()
        };
        oldAccountFile.close();

        std::string clearText = transform(obfuscatedContent);

        ss.str(clearText);
    }

    while (std::getline(oldAccountFile, line)) {
        bool invalidLine = (line.find("|||") == std::string::npos) || (line.find('*') != std::string::npos);

        if (invalidLine) {
            newAccountFile << line << "\n";
            continue;
        }

        bool shouldDelete = false;

        if (!stopAtFirst || !hasDeletedOne) {
            Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);

            switch (option.deleteOption) {
                case TransactionDeleteOption::TransactionName: {
                    if (transaction.getTransactionTitle() == option.optionValue) shouldDelete = true;
                    break;
                }
                case TransactionDeleteOption::AfterDate:
                case TransactionDeleteOption::ExactDate:
                case TransactionDeleteOption::BeforeDate: {
                    const DateObject lineDate = transaction.getTransactionDate();
                    const DateObject targetDate = DateObject::GetDateObjectFromString(option.optionValue, Date::DDMMYYYY);

                    if (option.deleteOption == TransactionDeleteOption::AfterDate) {
                        if (targetDate.CompareDate(lineDate) == -1) shouldDelete = true;
                    }
                    else if (option.deleteOption == TransactionDeleteOption::BeforeDate) {
                        if (targetDate.CompareDate(lineDate) == 1) shouldDelete = true;
                    }
                    else if (option.deleteOption == TransactionDeleteOption::ExactDate) {
                        if (targetDate.CompareDate(lineDate) == 0) shouldDelete = true;
                    }
                    break;
                }
                case TransactionDeleteOption::BelowBalanceAmount:
                case TransactionDeleteOption::AboveBalanceAmount:
                case TransactionDeleteOption::ExactBalanceAmount: {
                    double transactionAmount = transaction.getTransactionAmount();
                    double targetAmount = std::stod(option.optionValue);

                    if (option.deleteOption == TransactionDeleteOption::ExactBalanceAmount) {
                        if (transactionAmount == targetAmount) shouldDelete = true;
                    }
                    else if (option.deleteOption == TransactionDeleteOption::AboveBalanceAmount) {
                        if (transactionAmount > targetAmount) shouldDelete = true;
                    }
                    else if (option.deleteOption == TransactionDeleteOption::BelowBalanceAmount) {
                        if (transactionAmount < targetAmount) shouldDelete = true;
                    }
                    break;
                }
                case TransactionDeleteOption::TransactionType: {
                    TransactionType transactionType = transaction.getTransactionType();
                    if ((transactionType == TransactionType::Expense && option.optionValue == "expense") ||
                        (transactionType == TransactionType::Income && option.optionValue == "income") ||
                        (transactionType == TransactionType::InTransfer && option.optionValue == "in_transfer") ||
                        (transactionType == TransactionType::OutTransfer && option.optionValue == "out_transfer")) {
                        shouldDelete = true;
                    }
                    break;
                }
                case TransactionDeleteOption::TransactionIndex: {
                    try {
                        int targetIndex = std::stoi(option.optionValue);
                        if (transactionIndex == targetIndex) shouldDelete = true;
                    }
                    catch (std::invalid_argument &e) {
                        std::cout << "Invalid transaction index specified: " << option.optionValue << " | Must be valid integer! " << e.what() << '\n';
                    }
                    break;
                }
            }
            transactionIndex++;
        }

        if (shouldDelete) {
            hasDeletedOne = true;
            deletedTransactions++;
        } else {
            newAccountFile << line << '\n';
        }
    }

    oldAccountFile.close();
    newAccountFile.close();

    try {
        std::filesystem::copy_file(tempFilePath, accountPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Could not remove transaction --> " << e.what() << '\n';
        return false;
    }
    std::cout << "Removed " << deletedTransactions << " transactions.\n";
    return true;
}
*/
/*
bool Account::UpdateTransaction(const Transaction& newTransaction, const TransactionDeleteOptions& option) {
std::ifstream oldAccountFile(accountPath);
std::string tempFilePath = std::format("./{}/new_{}.cmacc", ACCOUNT_DIRECTORY_NAME, accountName);
std::ofstream newAccountFile(tempFilePath);

if (!oldAccountFile.is_open()) {
std::filesystem::remove(tempFilePath);
std::cout << "Could not open original account file for updating!\n";
return false;
}

if (!newAccountFile.is_open()) {
std::cout << "Could not open new acccount file for updating! (" << tempFilePath << ")\n";
return false;
}

std::string line;
int targetIndex = std::stoi(option.optionValue), currentIndex = 0;
bool updated = false;
while (std::getline(oldAccountFile, line)) {
if (line.empty() || line[0] == '*') {
newAccountFile << line << '\n';
continue;
}

if (targetIndex == currentIndex && !updated) {
newAccountFile << newTransaction.string(Date::DDMMYYYY) << '\n';
updated = true;
continue;
}

newAccountFile << line << '\n';
currentIndex++;
}

oldAccountFile.close();
newAccountFile.close();

try {
std::filesystem::copy_file(tempFilePath, accountPath, std::filesystem::copy_options::overwrite_existing);
std::filesystem::remove(tempFilePath);
}
catch (std::filesystem::filesystem_error& e) {
std::cout << "Failed to cleanup: " << e.what() << "Transaction update failed.\n";
return false;
}

return true;
}
*/

bool Account::UpdateTransaction(const Transaction& newTransaction, const TransactionDeleteOptions& option) {
    bool isObfuscated = accountPath.ends_with(".o_cmacc");

    std::ifstream oldAccountFile(
        accountPath,
        isObfuscated ? std::ios::binary : std::ios::in
    );

    std::string tempFilePath = isObfuscated
        ? std::format("./{}/new_{}.o_cmacc", ACCOUNT_DIRECTORY_NAME, accountName)
        : std::format("./{}/new_{}.cmacc", ACCOUNT_DIRECTORY_NAME, accountName);

    if (!oldAccountFile.is_open()) {
        std::filesystem::remove(tempFilePath);
        std::cout << "Could not open original account file for updating! (" << accountPath << ")\n";
        return false;
    }

    std::ofstream newAccountFile(
        tempFilePath,
        isObfuscated ? std::ios::binary : std::ios::out
    );

    if (!newAccountFile.is_open()) {
        std::cout << "Could not open new account file for updating! (" << tempFilePath << ")\n";
        return false;
    }
    int targetIndex = std::stoi(option.optionValue);
    int currentIndex = 0;
    bool updated = false;

    auto processLine = [&](const std::string& rawLine, std::string& outputBuffer) {
        std::string line = rawLine;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);

        if (transaction.getTransactionType() == TransactionType::UNKNOWN) {
            outputBuffer += line + '\n';
        } else {
            if (currentIndex == targetIndex && !updated) {
                outputBuffer += newTransaction.string(Date::DDMMYYYY) + '\n';
                updated = true;
                std::cout << "Successfully updated transaction index " << currentIndex << "!\n";
            } else {
                outputBuffer += line + '\n';
            }
            currentIndex++;
        }
    };

    if (!isObfuscated) {
        std::string line;
        std::string buffer;
        while (std::getline(oldAccountFile, line)) {
            processLine(line, buffer);
        }
        newAccountFile << buffer;
    }
    else {
        std::string obfuscatedContent{
            std::istreambuf_iterator<char>(oldAccountFile),
            std::istreambuf_iterator<char>()
        };
        oldAccountFile.close();

        std::string clearText = transform(obfuscatedContent);

        std::stringstream ss(clearText);
        std::string updatedContent;
        std::string line;

        while (std::getline(ss, line)) {
            processLine(line, updatedContent);
        }

        std::string newObfuscatedContent = transform(updatedContent);
        newAccountFile.write(newObfuscatedContent.data(), newObfuscatedContent.size());
    }

    if (oldAccountFile.is_open()) oldAccountFile.close();
    newAccountFile.close();

    try {
        std::filesystem::copy_file(tempFilePath, accountPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Failed to cleanup: " << e.what() << " | Transaction update failed.\n";
        return false;
    }

    return true;
}

std::unordered_map<int, Transaction> Account::GetTransactionsOfType(const TransactionType& transactionType) const {
    bool isObfuscated = accountPath.ends_with(".o_cmacc");
    std::unordered_map<int, Transaction> fetchedTransactions;
    std::ifstream accFile(accountPath, isObfuscated ? std::ios::binary : std::ios::in);
    if (!accFile.is_open()) {
        std::cout << "Could not open account file: " << accountPath << '\n';
        return fetchedTransactions;
    }
    std::string line;

    int index = 0;
    if (!isObfuscated) {
        while (std::getline(accFile, line)) {
            Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);
            if (transaction.getTransactionType() == TransactionType::UNKNOWN) continue;
            if (transaction.getTransactionType() == transactionType) fetchedTransactions.emplace(index, transaction);
            index++;
        }
    }
    else {
        std::string obfuscatedContent{
            std::istreambuf_iterator<char>(accFile),
            std::istreambuf_iterator<char>()
        };
        accFile.close();

        std::string clearText = transform(obfuscatedContent);
        std::stringstream ss(clearText);

        while (std::getline(ss, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);
            if (transaction.getTransactionType() == TransactionType::UNKNOWN) continue;
            if (transaction.getTransactionType() == transactionType) fetchedTransactions.emplace(index, transaction);
            index++;
        }
    }
    return fetchedTransactions;
}

std::unordered_map<int, Transaction> Account::GetTransactions() {
    bool isObfuscated = accountPath.ends_with(".o_cmacc");
    std::unordered_map<int, Transaction> fetchedTransactions;

    std::ifstream accFile(accountPath, isObfuscated ? std::ios::binary : std::ios::in);
    if (!accFile.is_open()) {
        std::cout << "Could not open account file: " << accountPath << '\n';
        return fetchedTransactions;
    }

    int index = 0;
    std::string line;

    if (!isObfuscated) {
        while (std::getline(accFile, line)) {
            Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);
            if (transaction.getTransactionType() == TransactionType::UNKNOWN) continue;
            fetchedTransactions.emplace(index, transaction);
            index++;
        }
    }
    else {
        std::string obfuscatedContent{
            std::istreambuf_iterator<char>(accFile),
            std::istreambuf_iterator<char>()
        };
        accFile.close();

        std::string clearText = transform(obfuscatedContent);
        std::stringstream ss(clearText);

        while (std::getline(ss, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            Transaction transaction = GetTransactionFromLine(line, accountDefaultCurrency);
            if (transaction.getTransactionType() == TransactionType::UNKNOWN) continue;
            fetchedTransactions.emplace(index, transaction);
            index++;
        }
    }

    return fetchedTransactions;
}

Account Account::Load(const std::filesystem::path& accPath) {
    AccountParams params;

    if (!std::filesystem::exists(accPath)) {
        std::cout << "No file @ path: " << accPath.string() << " | Could not load account!\n";
        return {};
    }

    std::ifstream accFile(accPath, std::ios::beg);
    std::string line;

    while (std::getline(accFile, line)) {
        if (line.empty() || line[2] == '*') continue;

        if (line[2] == ' ') {
            size_t colonPos = line.find(':');

            size_t valueStartPos = colonPos + 2;
            size_t trailingStarsPos = line.rfind("**");

            std::string key, value;

            if (colonPos != std::string::npos && trailingStarsPos != std::string::npos && colonPos < trailingStarsPos) {
                size_t keyStartPos = 3;
                size_t keyLength = colonPos - keyStartPos;
                size_t valueLength = (trailingStarsPos - 1) - valueStartPos;

                key = line.substr(keyStartPos, keyLength);
                value = line.substr(valueStartPos, valueLength);
            }

            if (key == "NAME") {
                params.accountName = value;
            }
            else if (key == "CREATION DATE") {
                params.accountCreationDate = DateObject::GetDateObjectFromString(value);
            }
            else if (key == "ACCOUNT TYPE") {
                params.accountType = value;
            }
            else if (key == "CATEGORY") {
                params.accountCategory = value;
            }
            else if (key == "DEFAULT CURRENCY") {
                params.accountDefaultCurrency = value;
            }
            else if (key == "BALANCE") {
                params.startingBalance = Money::GetCorrectDouble(value);
            }
        }
    }
    accFile.close();
    return {params};
}

Account Account::LoadObfuscated(const std::filesystem::path &filePath) {
    AccountParams params;

    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        std::cout << "Could not open file: " << filePath << '\n';
        return Account(params, false, true);
    }

    std::string obfuscatedText(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );
    file.close();

    std::string clearText = transform(obfuscatedText);

    std::stringstream textStream(clearText);
    std::string line;

    while (std::getline(textStream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;

        std::string rawKey = line.substr(0, colonPos);
        std::string rawValue = line.substr(colonPos + 1);

        auto clean = [](std::string s) {
            size_t start = s.find_first_not_of("* \t");
            if (start == std::string::npos) return std::string("");
            size_t end = s.find_last_not_of("* \t");
            return s.substr(start, end - start + 1);
        };

        std::string key = clean(rawKey);
        std::string value = clean(rawValue);

        if (key == "NAME") params.accountName = value;
        else if (key == "CREATION DATE") params.accountCreationDate = DateObject::GetDateObjectFromString(value);
        else if (key == "ACCOUNT TYPE") params.accountType = value;
        else if (key == "CATEGORY") params.accountCategory = value;
        else if (key == "DEFAULT CURRENCY") params.accountDefaultCurrency = value;
        else if (key == "BALANCE") params.startingBalance = Money::GetCorrectDouble(value);
    }

    return Account(params, false, true);
}

bool Account::Update(const AccountParams& newParams) {
    std::filesystem::path targetPath = std::filesystem::path(ACCOUNT_DIR_PATH) / (newParams.accountName + ".cmacc");
    std::filesystem::path tempFilePath = std::filesystem::path(ACCOUNT_DIR_PATH) / ("new_" + newParams.accountName + ".cmacc");

    std::ifstream oldFile(accountPath);
    std::ofstream newFile(tempFilePath);

    if (!oldFile.is_open() || !newFile.is_open()) return false;
    WriteAccountHeaderInformation(newFile, newParams);

    std::string line;
    while (std::getline(oldFile, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line.empty()) {
            newFile << '\n';
            continue;
        }
        if (line[0] == '[') {
            newFile << line << '\n';
            continue;
        }
        if (line[0] == '*') continue;

        newFile << line << '\n';
    }

    oldFile.close();
    newFile.close();

    try {
        if (std::filesystem::path(accountPath) != targetPath && std::filesystem::exists(accountPath)) {
            std::filesystem::remove(accountPath);
        }

        std::filesystem::copy_file(tempFilePath, targetPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);

        this->accountName = newParams.accountName;
        this->accountPath = targetPath.string();
    }
    catch (const std::filesystem::filesystem_error &e) {
        std::cout << "Could not update account " << accountName << " ---> " << e.what() << std::endl;
        return false;
    }

    return true;
}

bool Account::UpdateObfuscated(const AccountParams &newParams) {
    std::ifstream oldFile(accountPath, std::ios::binary);
    if (!oldFile.is_open()) {
        std::cout << "Could not open original account file for updating! (" << accountPath << ")\n";
        return false;
    }

    std::string rawObfuscated{
        std::istreambuf_iterator<char>(oldFile),
        std::istreambuf_iterator<char>()
    };
    oldFile.close();

    std::string clearTextBuffer;
    std::ofstream dummyStream;
    WriteAccountHeaderInformation(dummyStream, newParams, true, &clearTextBuffer);

    std::string oldClearText = transform(rawObfuscated);
    std::stringstream ss(oldClearText);
    std::string line;

    while (std::getline(ss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.starts_with('*')) continue;

        clearTextBuffer += line + '\n';
    }

    std::string newObfuscatedData = transform(clearTextBuffer);

    std::filesystem::path targetPath = std::filesystem::path(ACCOUNT_DIR_PATH) / (newParams.accountName + ".o_cmacc");
    std::filesystem::path tempFilePath = std::filesystem::path(ACCOUNT_DIR_PATH) / ("new_" + newParams.accountName + ".o_cmacc");

    std::ofstream newFile(tempFilePath, std::ios::binary);
    if (!newFile.is_open()) {
        std::cout << "Could not open temporary account file for updating! (" << tempFilePath.string() << ")\n";
        return false;
    }

    newFile.write(newObfuscatedData.data(), static_cast<std::streamsize>(newObfuscatedData.size()));
    newFile.close();

    try {
        if (std::filesystem::path(accountPath) != targetPath && std::filesystem::exists(accountPath)) {
            std::filesystem::remove(accountPath);
        }

        std::filesystem::copy_file(tempFilePath, targetPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);

        this->accountName = newParams.accountName;
        this->accountPath = targetPath.string();
    }
    catch (const std::filesystem::filesystem_error &e) {
        std::cout << "Could not update account " << accountName << " ---> " << e.what() << '\n';
        return false;
    }

    return true;
}

bool Account::Save() {
    if (accountName.find("No account name") != std::string::npos || accountName.empty()) return false;

    AccountParams newParams = {
        accountName,
        accountCategory,
        GetStringFromAccountType(accountType),
        std::string(GetStringFromCurrency(accountDefaultCurrency)),
        accountCreationDate,
        balance.toDouble()
    };

    bool isOldObfuscated = accountPath.ends_with(".o_cmacc");

    std::ifstream oldFile(accountPath, isOldObfuscated ? std::ios::binary : std::ios::in);
    if (!oldFile.is_open()) {
        std::cout << "Could not open old account file (" << accountPath << ")\n";
        return false;
    }

    std::filesystem::path targetPath = std::filesystem::path(ACCOUNT_DIR_PATH) / (accountName + ".cmacc");
    std::filesystem::path tempFilePath = std::filesystem::path(ACCOUNT_DIR_PATH) / ("new_" + accountName + ".cmacc");

    std::ofstream newFile(tempFilePath);
    if (!newFile.is_open()) {
        std::cout << "Could not open new account file (" << tempFilePath.string() << ")\n";
        oldFile.close();
        return false;
    }
    WriteAccountHeaderInformation(newFile, newParams);

    if (isOldObfuscated) {
        std::string rawObfuscated{
            std::istreambuf_iterator<char>(oldFile),
            std::istreambuf_iterator<char>()
        };
        oldFile.close();

        std::string clearText = transform(rawObfuscated);
        std::stringstream ss(clearText);
        std::string line;

        while (std::getline(ss, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();

            if (line.empty() || line.starts_with('*')) continue;

            newFile << line << '\n';
        }
    }
    else {
        std::string line;
        while (std::getline(oldFile, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();

            if (line.empty() || line.starts_with('*')) continue;

            newFile << line << '\n';
        }
        oldFile.close();
    }

    newFile.close();

    try {
        if (isOldObfuscated || accountPath != targetPath.string()) {
            if (std::filesystem::exists(accountPath)) {
                std::filesystem::remove(accountPath);
            }
        }

        std::filesystem::copy_file(tempFilePath, targetPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);

        this->accountPath = targetPath.string();
    }
    catch (const std::filesystem::filesystem_error &e) {
        std::cout << "Could not save account " << accountName << " ---> " << e.what() << '\n';
        return false;
    }

    return true;
}

bool Account::SaveObfuscated() {
    if (accountName.empty()) return false;
    AccountParams newParams = {
        accountName,
        accountCategory,
        GetStringFromAccountType(accountType),
        std::string(GetStringFromCurrency(accountDefaultCurrency)),
        accountCreationDate,
        balance.toDouble()
    };

    bool isOldObfuscated = accountPath.ends_with(".o_cmacc");

    std::ifstream oldFile(accountPath, isOldObfuscated ? std::ios::binary : std::ios::in);
    if (!oldFile.is_open()) {
        std::cout << "Could not open old account file (" << accountPath << ")\n";
        return false;
    }

    std::filesystem::path targetPath = std::filesystem::path(ACCOUNT_DIR_PATH) / (accountName + ".o_cmacc");
    std::filesystem::path tempFilePath = std::filesystem::path(ACCOUNT_DIR_PATH) / ("new_" + accountName + ".o_cmacc");

    std::ofstream newFile(tempFilePath, std::ios::binary);
    if (!newFile.is_open()) {
        std::cout << "Could not open new account file (" << tempFilePath.string() << ")\n";
        oldFile.close();
        return false;
    }

    std::string accountText;
    WriteAccountHeaderInformation(newFile, newParams, true, &accountText);

    if (isOldObfuscated) {
        std::string rawObfuscated{
            std::istreambuf_iterator<char>(oldFile),
            std::istreambuf_iterator<char>()
        };
        oldFile.close();

        std::string oldClearText = transform(rawObfuscated);
        std::stringstream ss(oldClearText);
        std::string line;

        while (std::getline(ss, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty() || line.starts_with('*')) continue;

            accountText += line + '\n';
        }
    }
    else {
        std::string line;
        while (std::getline(oldFile, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();

            if (line.empty() || line.starts_with('*')) continue;

            accountText += line + '\n';
        }
        oldFile.close();
    }

    std::string obfuscatedData = transform(accountText);
    newFile.write(obfuscatedData.data(), static_cast<std::streamsize>(obfuscatedData.size()));
    newFile.close();

    try {
        if (!isOldObfuscated && std::filesystem::exists(accountPath)) {
            std::filesystem::remove(accountPath);
        }

        std::filesystem::copy_file(tempFilePath, targetPath, std::filesystem::copy_options::overwrite_existing);
        std::filesystem::remove(tempFilePath);

        this->accountPath = targetPath.string();
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cout << "Failed to replace account file: " << e.what() << '\n';
        return false;
    }

    return true;
}

std::vector<Account> Account::GetAllAccounts() {
    std::vector<Account> accounts;
    const std::filesystem::directory_iterator& accountFiles = std::filesystem::directory_iterator(ACCOUNT_DIR_PATH);

    for (const auto& path : accountFiles) {
        if (!path.exists() || !path.path().filename().string().ends_with(".cmacc") || path.path().filename().string().ends_with(".o_cmacc")) continue;
        Account loadedAccount = (path.path().filename().string().ends_with(".o_cmacc") ? LoadObfuscated(path) : Load(path));
        if (loadedAccount.getAccountName() != "No account name") accounts.push_back(loadedAccount);
    }

    return accounts;
}
#include "../Headers/Rates.h"

void Account::recalculateBalance() {
    Money dbBal = 0.0;
    for (const auto& [index, transaction] : GetTransactions()) {
        double transactionAm = transaction.getTransactionAmount();

        if (GetStringFromCurrency(accountDefaultCurrency) != GetStringFromCurrency(transaction.getTransactionCurrency())) {
            transactionAm = GetConvertedRate(transaction.getTransactionCurrency(), accountDefaultCurrency, transactionAm);
        }
        Money am(transactionAm);

        switch (transaction.getTransactionType()) {
            case TransactionType::OutTransfer:
            case TransactionType::Expense:
                dbBal -= am;
                break;
            case TransactionType::InTransfer:
            case TransactionType::Income:
                dbBal += am;
                break;
            default: break;
        }
    }

    if (!globalConfig::allow_negative_balance) {
        dbBal = Money(std::clamp(dbBal.toDouble(), 0.0, DBL_MAX));
    }

    balance = dbBal;
}

double Account::CalculateExpenseTransactions() const {
    Money calculated = 0.0;

    for (const auto& [index, transaction] : GetTransactionsOfType(TransactionType::Expense)) {
        calculated += transaction.getTransactionAmount();
    }

    for (const auto& [index, transaction] : GetTransactionsOfType(TransactionType::OutTransfer)) {
        calculated += transaction.getTransactionAmount();
    }
    return calculated.toDouble();
}
double Account::CalculateIncomeTransactions() const {
    Money calculated = 0.0;

    for (const auto& [index, transaction] : GetTransactionsOfType(TransactionType::Income)) {
        calculated += transaction.getTransactionAmount();
    }

    for (const auto& [index, transaction] : GetTransactionsOfType(TransactionType::InTransfer)) {
        calculated += transaction.getTransactionAmount();
    }
    return calculated.toDouble();
}