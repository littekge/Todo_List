#include "Command.h"

CLI::Command::Command() = default;
        
//constructor
CLI::Command::Command(std::string n, std::string d, std::function<void(void)> f) {
    name = n;
    description = d;
    funct = f;
}

void CLI::Command::run(std::vector<std::string> inputArgs) {
    for (auto it = inputArgs.begin(); it != inputArgs.end();  ++it) {
        if (args.count(*it) == 1) {
            args[*it]->enable = true;
            if (args[*it]->needsData() && (it + 1) != inputArgs.end()) {
                args[*it]->data = *(it+1);
                it++;
            }
        } else {
            reset();
            throw std::runtime_error(what());
        }
    }
    funct();
    reset();
}

void CLI::Command::reset() {
    for (auto& a : args) {
        if (a.second) a.second->reset();
    }
}

std::string CLI::Command::what() {
    return "usage:\n" + name + "\n" + description + "";
}

void CLI::Command::add(iArgument& arg) {
    
}