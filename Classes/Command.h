//
// Created by alexa on 23/08/2026.
//

#ifndef CMONEY_COMMAND_H
#define CMONEY_COMMAND_H


class Command {
public:
    virtual ~Command() = default;
    virtual void execute(std::vector<std::string> args)=0;
    virtual std::string getInfo()=0;
};


#endif //CMONEY_COMMAND_H
