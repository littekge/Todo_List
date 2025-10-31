#include "command.h"

/*---------- ARGUMENTS ----------*/

Argument::Argument() = default;

Argument::Argument(std::string n, bool nd) {
    name = n;
    needsData_ = nd;
    enable = false;
    data = "";
}

bool Argument::needsData() { 
    return needsData_; 
}

void Argument::reset() {
    enable = false;
    data = "";
}

/*---------- COMMANDS ----------*/

Command::Command() = default;
        
//constructor
Command::Command(std::string n, std::string d, std::function<void(void)> f) {
    name = n;
    description = d;
    funct = f;
    std::unordered_map<std::string, std::unique_ptr<iArgument>> a;
    args = std::move(a);
}

void Command::run(std::vector<std::string> inputArgs) {
    for (auto it = inputArgs.begin(); it != inputArgs.end();  ++it) {
        if (args.count(*it) == 1) {
            args[*it]->enable = true;
            if (args[*it]->needsData() && (it + 1) != inputArgs.end()) {
                args[*it]->data = *(it+1);
                it++;
            }
        } else {
            reset();
            throw std::runtime_error("exception occurred");
        }
    }
    funct();
    reset();
}

void Command::reset() {
    for (auto& a : args) {
        if (a.second) a.second->reset();
    }
}

std::string Command::what() {
    return "usage:\n" + name + "\n" + description + "";
}