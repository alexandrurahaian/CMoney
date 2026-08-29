#ifndef CMONEY_COMMANDREGISTRY_H
#define CMONEY_COMMANDREGISTRY_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>        // Added missing header

#include "Command.h"
#include "AccountCommand.h"

class Account;

class CommandRegistry {
private:
    std::unordered_map<std::string, std::unique_ptr<AccountCommand>> account_commands;
    std::unordered_map<std::string, std::unique_ptr<Command>> commands;
public:
    ~CommandRegistry()=default;

    bool isAccountCommand(const std::string& commandName) const;
    bool isCommand(const std::string& commandName) const;

    void RegisterAccountCommand(const std::string& commandName, std::unique_ptr<AccountCommand> pointer);
    void RegisterCommand(const std::string& commandName, std::unique_ptr<Command> pointer);
    void TryExecuteCommandAccountCommand(std::unique_ptr<Account>& tracker, const std::vector<std::string>& args);
    void TryExecuteCommand(const std::vector<std::string>& args);
    void DisplayAllCommands() const;
};

#endif //CMONEY_COMMANDREGISTRY_H