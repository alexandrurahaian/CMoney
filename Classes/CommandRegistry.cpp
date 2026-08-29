//
// Created by alexa on 19/08/2026.
//

#include "CommandRegistry.h"
#include "AccountCommand.h"
#include "Command.h"

#include <memory>
#include <string>
#include <iostream>

void CommandRegistry::RegisterAccountCommand(const std::string& commandName, std::unique_ptr<AccountCommand> pointer) {
    account_commands[commandName] = std::move(pointer);
}

void CommandRegistry::RegisterCommand(const std::string& commandName, std::unique_ptr<Command> pointer) {
    commands[commandName] = std::move(pointer);
}

void CommandRegistry::TryExecuteCommandAccountCommand(std::unique_ptr<Account>& tracker, const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Unknown command (argument vector empty!)" << std::endl;
        return;
    }

    const std::string& command = args[0];
    const auto cmd = account_commands.find(command);
    if (cmd == account_commands.end()) {
        std::cout << "Unknown command: " << command << std::endl;
        return;
    }
    cmd->second->execute(tracker, args);
}

void CommandRegistry::TryExecuteCommand(const std::vector<std::string> &args) {
    if (args.empty()) {
        std::cout << "Unknown command (argument vector empty!)" << std::endl;
        return;
    }

    const std::string& command = args[0];
    const auto cmd = commands.find(command);
    if (cmd == commands.end()) {
        std::cout << "Unknown command: " << command << std::endl;
        return;
    }
    cmd->second->execute(args);
}

void CommandRegistry::DisplayAllCommands() const {
    std::cout << "------------- COMMANDS -------------" << std::endl;
    std::cout << "------------- REGULAR COMMANDS -------------" << std::endl;
    for (auto& cmd : commands) {
        std::cout << cmd.first << " - " << cmd.second->getInfo() << "\n";
    }
    std::cout << "------------- ACCOUNT COMMANDS -------------" << std::endl;
    for (auto& cmd : account_commands) {
        std::cout << cmd.first << " - " << cmd.second->getInfo() << "\n";
    }
    std::cout << "--------------------------" << std::endl;
}

bool CommandRegistry::isAccountCommand(const std::string &commandName) const {
    return account_commands.contains(commandName);
}

bool CommandRegistry::isCommand(const std::string &commandName) const {
    return commands.contains(commandName);
}