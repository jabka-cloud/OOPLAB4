#pragma once
#include <string>

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual std::string execute() = 0;
    virtual std::string getName() const = 0;
};
