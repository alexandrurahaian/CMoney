//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_COMMANDS_H
#define CMONEY_COMMANDS_H

#include <filesystem>

#include "../Classes/Account.h"
#include "../Classes/AccountCommand.h"
#include "../Classes/Command.h"

class Account;

// ACCOUNT COMMANDS

std::unordered_map<int, std::filesystem::path> GetAccountPaths();

class Add : public AccountCommand {
public:
    void execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args);
    std::string getInfo();
};

class Balance : public AccountCommand {
public:
    void execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args);
    std::string getInfo();
};

class LoadAccount : public AccountCommand {
public:
    void execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args);
    std::string getInfo();
};

class MakeAccount : public AccountCommand {
public:
    void execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args);
    std::string getInfo();
};

class DeleteAccount : public AccountCommand {
public:
    void execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args);
    std::string getInfo();
};

class AddTransaction: public AccountCommand {
public:
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};

class RemoveTransaction: public AccountCommand {
public:
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};

class ListTransactions: public AccountCommand {
public:
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};

class UpdateTransaction: public AccountCommand {
public:
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};

class UpdateAccount: public AccountCommand {
public:
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};

class UnloadAccount: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};

class ObfuscateLoadedAcc: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};
class DeobfuscateLoadedAcc: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};
class LoadFile: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};
class ConvertTransactionAmount: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};
class ConvertWholeAccount: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};
class GetNetWorth: public AccountCommand {
    void execute(std::unique_ptr<Account> &tracker, std::vector<std::string> args);
    std::string getInfo();
};
// COMMANDS

class ListAccount : public Command {
public:
    void execute(std::vector<std::string> args);
    std::string getInfo();
};

class ChangeDateFormat : public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeMaxAccounts : public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeDefaultCurrency : public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeCurrencyPosition : public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeAccountNameLengthMax : public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeAllowNegativeBalance : public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeAutoBackups: public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeConfirmOnDelete: public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeMaxBackups: public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeFutureDates: public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};
class ChangeObfuscate: public Command {
    void execute(std::vector<std::string> args);
    std::string getInfo();
};

#endif //CMONEY_COMMANDS_H
