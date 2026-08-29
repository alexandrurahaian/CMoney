//
// Created by alexa on 19/08/2026.
//

#ifndef CMONEY_ACCOUNTCOMMAND_H
#define CMONEY_ACCOUNTCOMMAND_H

#include <vector>
#include <string>

class Account;

class AccountCommand {
public:
    virtual ~AccountCommand() = default;
    virtual void execute(std::unique_ptr<Account>& tracker, std::vector<std::string> args)=0;
    virtual std::string getInfo()=0;
};


#endif //CMONEY_ACCOUNTCOMMAND_H
