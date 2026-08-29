#include <filesystem>
#include <iostream>
#include "Classes/Account.h"
#include "Classes/CommandRegistry.h"
#include "Classes/CurrencyHandler.h"
#include "Headers/Commands.h"
#include "Headers/Utility.h"
#include "Headers/Enums.h"
#include "Headers/Configuration.h"
#include "Headers/Rates.h"

static void RefreshAccountBalances() {
    std::vector<Account> accounts = Account::GetAllAccounts();
    for (auto& account : accounts) {
        if (account.getAccountName().find("No account name") != std::string::npos) continue;
        account.recalculateBalance();
        bool saveRes = (account.getAccountPath().ends_with(".o_cmacc") ? account.SaveObfuscated() : account.Save());
        if (!saveRes) std::cout << "Failed to update account balance for: " << account.getAccountPath() << '\n';
    }
}

static std::string_view TrimWhitespace(std::string_view sv) {
    constexpr std::string_view whitespace = " \t\r\n";

    size_t start = sv.find_first_not_of(whitespace);
    if (start == std::string_view::npos) {
        return "";
    }

    size_t end = sv.find_last_not_of(whitespace);
    return sv.substr(start, end - start + 1);
}

static std::vector<std::string> GetArguments(const std::string_view& raw_command) {
    std::vector<std::string> args;
    size_t i = 0;
    size_t len = raw_command.length();

    auto add_trimmed_arg = [&args](std::string_view token) {
        std::string_view trimmed = TrimWhitespace(token);
        if (!trimmed.empty()) {
            args.emplace_back(trimmed);
        }
    };

    while (i < len) {
        i = raw_command.find_first_not_of(" \t\r\n", i);
        if (i == std::string_view::npos) break;

        if (raw_command[i] == '"') {
            i++;
            size_t end = raw_command.find('"', i);

            if (end == std::string_view::npos) {
                add_trimmed_arg(raw_command.substr(i));
                break;
            } else {
                add_trimmed_arg(raw_command.substr(i, end - i));
                i = end + 1;
            }
        } else {
            size_t end = raw_command.find_first_of(" \t\r\n", i);
            if (end == std::string_view::npos) {
                add_trimmed_arg(raw_command.substr(i));
                break;
            } else {
                add_trimmed_arg(raw_command.substr(i, end - i));
                i = end;
            }
        }
    }

    return args;
}

static void InitAccountCommands(CommandRegistry& registry) {
    registry.RegisterAccountCommand("loadacc", std::make_unique<LoadAccount>());
    registry.RegisterAccountCommand("balance", std::make_unique<Balance>());
    registry.RegisterAccountCommand("makeacc", std::make_unique<MakeAccount>());
    registry.RegisterAccountCommand("deleteacc", std::make_unique<DeleteAccount>());
    registry.RegisterAccountCommand("addtran", std::make_unique<AddTransaction>());
    registry.RegisterAccountCommand("rmvtran", std::make_unique<RemoveTransaction>());
    registry.RegisterAccountCommand("ltran", std::make_unique<ListTransactions>());
    registry.RegisterAccountCommand("updatetran", std::make_unique<UpdateTransaction>());
    registry.RegisterAccountCommand("updateacc", std::make_unique<UpdateAccount>());
    registry.RegisterAccountCommand("unloadacc", std::make_unique<UnloadAccount>());
    registry.RegisterAccountCommand("loadaccfile", std::make_unique<LoadFile>());
    registry.RegisterAccountCommand("obfuscate", std::make_unique<ObfuscateLoadedAcc>());
    registry.RegisterAccountCommand("deobfuscate", std::make_unique<DeobfuscateLoadedAcc>());
    registry.RegisterAccountCommand("cnvtranam", std::make_unique<ConvertTransactionAmount>());
    registry.RegisterAccountCommand("cnvacc", std::make_unique<ConvertWholeAccount>());
    registry.RegisterAccountCommand("networth", std::make_unique<GetNetWorth>());
}

static void InitCommands(CommandRegistry& registry) {
    registry.RegisterCommand("lacc", std::make_unique<ListAccount>());
    registry.RegisterCommand("changedatef", std::make_unique<ChangeDateFormat>());
    registry.RegisterCommand("changemaxaccs", std::make_unique<ChangeMaxAccounts>());
    registry.RegisterCommand("changedefaultcurr", std::make_unique<ChangeDefaultCurrency>());
    registry.RegisterCommand("changecurrencypos", std::make_unique<ChangeCurrencyPosition>());
    registry.RegisterCommand("changemaxaccnamelen", std::make_unique<ChangeAccountNameLengthMax>());
    registry.RegisterCommand("changeallownegbal", std::make_unique<ChangeAllowNegativeBalance>());
    registry.RegisterCommand("changeautobackup", std::make_unique<ChangeAutoBackups>());
    registry.RegisterCommand("changeconfondelete", std::make_unique<ChangeConfirmOnDelete>());
    registry.RegisterCommand("changemaxbackups", std::make_unique<ChangeMaxBackups>());
    registry.RegisterCommand("changeallowfuturedates", std::make_unique<ChangeFutureDates>());
    registry.RegisterCommand("changeobfs", std::make_unique<ChangeObfuscate>());
}

static void OutputWatermark() {
    std::cout << R"(
    mmmm   mmm  mmm
  ##""""#  ###  ###
 ##"       ########   m####m   ##m####m   m####m   "##  ###
 ##        ## ## ##  ##"  "##  ##"   ##  ##mmmm##   ##m ##
 ##m       ## "" ##  ##    ##  ##    ##  ##""""""    ####"
  ##mmmm#  ##    ##  "##mm##"  ##    ##  "##mmmm#     ###
    """"   ""    ""    """"    ""    ""    """""      ##
                                                    ###
                                                            )" << std::endl;
    std::cout << "Version: " << CURRENT_VERSION << " | Latest version: " << GetLatestVersion() << std::endl;
    std::cout << "Type 'help' for a list of commands.\n\n\n\n: ";
}

static void InitialiseCurrency() {
    CurrencyHandler::loadRates();
    CurrencyHandler::loadSymbols();
}

int main() {

    bool config = LoadConfigurationFromFile();
    if (!config) {
        std::cout << "Failed to load configuration file!" << std::endl;
        return 1;
    }
    if (!std::filesystem::is_directory(ACCOUNT_DIR_PATH)) {
        std::filesystem::create_directory(ACCOUNT_DIR_PATH);
    }

    InitialiseCurrency();
    CommandRegistry cmdRegistry;
    InitAccountCommands(cmdRegistry);
    InitCommands(cmdRegistry);
    RefreshAccountBalances();
    OutputWatermark();
    GetConversionRates();
    std::string raw_command;
    std::getline(std::cin, raw_command);

    std::unique_ptr<Account> acc = nullptr;
    while (raw_command != "exit" && raw_command != "e") {
        if (raw_command == "help") {
            cmdRegistry.DisplayAllCommands();
            std::cout << ": ";
            std::getline(std::cin, raw_command);
            continue;
        }
        std::vector<std::string> commandArgs = GetArguments(raw_command);

        if (raw_command.empty()) {
            std::cout << ": ";
            std::getline(std::cin, raw_command);
            continue;
        }

        if (!cmdRegistry.isAccountCommand(commandArgs[0]) && !cmdRegistry.isCommand(commandArgs[0])) {
            std::cout << "Unknown command: " << commandArgs[0] << "\nEnter 'help' for a list of all valid commands.\n";
            std::cout << ": ";
            std::getline(std::cin, raw_command);
            continue;
        }

        if (cmdRegistry.isAccountCommand(commandArgs[0])) {

            if (commandArgs[0] != "loadacc" && commandArgs[0] != "makeacc" && commandArgs[0] != "unloadacc" && acc == nullptr) {
                std::cout << "Please load an account first using loadacc before attempting to run account commands!\n";
                std::cout << ": ";
                std::getline(std::cin, raw_command);
                continue;
            }
            cmdRegistry.TryExecuteCommandAccountCommand(acc, commandArgs);
        }
        else if (cmdRegistry.isCommand(commandArgs[0])) cmdRegistry.TryExecuteCommand(commandArgs);

        std::cout << ": ";
        std::getline(std::cin, raw_command);
    }
    return 0;
}