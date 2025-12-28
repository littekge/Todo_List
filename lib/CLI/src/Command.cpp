#include "Command.h"
        
//constructor
CLI::Command::Command(std::string n, std::string d, std::function<void(Context ctx)> f) {
    name = n;
    description = d;
    funct = f;
}

void CLI::Command::run(Context ctx) {
    funct(ctx);
}

bool CLI::Command::hasArg(std::string s) {
    return name_ref.count(s) == 1;
}
bool CLI::Command::hasArg(int p) {
    if (p >= 0) {
        return pos_ref.count(p) == 1;
    } else {
        throw std::runtime_error("Error: positional argument position is negative! If you're seeing this, something has gone horribly wrong");
    }
}

void CLI::Command::addArgument(Argument a) {
    if (!hasArg(a.getName()) && !hasArg(a.getPosition())) {
        
    }
}

void CLI::Command::add_flag(std::string n, std::string d) {
    if (!hasArg(n)) {
        args.push_back(Argument(n, d, -1, false));
    } else {
        throw std::logic_error("Error: argument with name/alias \"" + n + "\" is already defined in command \"" + name + "\"");
    }
}

void CLI::Command::add_option(std::string n, std::string d) {
    if (!hasArg(n)) {
        metadata[n] = Argument(n, d, -1, true);
    } else {
        throw std::logic_error("Error: argument with name/alias \"" + n + "\" is already defined in command \"" + name + "\"");
    }
}

void CLI::Command::add_positional(std::string n, std::string d, int p) {
    if (!hasArg(n)) {
        metadata[n] = Argument(n, d, p, false);
    } else {
        throw std::logic_error("Error: argument with name/alias \"" + n + "\" is already defined in command \"" + name + "\"");
    }
}

std::string CLI::Command::what() {
    return "usage:\n" + name + "\n" + description + "";
}