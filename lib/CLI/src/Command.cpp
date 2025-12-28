#include "Command.h"
        
//constructor
CLI::Command::Command(std::string n, std::string d, std::function<void(Context ctx)> f) {
    name = n;
    description = d;
    funct = f;
}

void CLI::Command::run(Context ctx) const {
    funct(ctx);
}

bool CLI::Command::hasArg(std::string s) const {
    return args.count(s) == 1;
}
bool CLI::Command::hasArg(int p) const {
    return pos_ref.count(p) == 1;
}

void CLI::Command::addArgument(Argument a) {
    if (!hasArg(a.getName())) {
        if (a.getPosition() == -1) {
            args.insert({a.getName(), a});
        } else if (a.getPosition() >= 0 && !hasArg(a.getPosition())) {
            args.insert({a.getName(), a});
            pos_ref.insert({a.getPosition(), &args.at(a.getName())});
        } else {
            throw std::logic_error("Error: positional argument with position \"" + std::to_string(a.getPosition()) + "\" is already defined in command \"" + name + "\", or argument position is negative");
        }
    } else {
        throw std::logic_error("Error: argument with name/alias \"" + a.getName() + "\" is already defined in command \"" + name + "\"");
    }
}

void CLI::Command::add_flag(std::string n, std::string d) {
    addArgument(Argument(n, d, -1, false));
}

void CLI::Command::add_option(std::string n, std::string d) {
    addArgument(Argument(n, d, -1, true));
}

void CLI::Command::add_positional(std::string n, std::string d, int p) {
    addArgument(Argument(n, d, p, false));
}

void CLI::Command::eraseArg(std::string s) {
    if (hasArg(s)) {
        if(args.at(s).getPosition() >= 0) {
            pos_ref.erase(args.at(s).getPosition());
        }
        args.erase(s);
    } else {
        throw std::runtime_error("Error: erasure failed; argument with name \"" + s + "\" does not exist in command \"" + name + "\"");
    }
}

void CLI::Command::eraseArg(int p) {
    if (hasArg(p)) {
        args.erase(pos_ref.at(p)->getName());
        pos_ref.erase(p);
    } else {
        throw std::runtime_error("Error: erasure failed; argument with position\"" + std::to_string(p) + "\" does not exist in command \"" + name + "\"");
    }
}

CLI::Argument CLI::Command::getArg(std::string s) const {
    if (hasArg(s)) {
        return args.at(s);
    }
}
CLI::Argument CLI::Command::getArg(int p) const {
    if (hasArg(p)) {
        return *pos_ref.at(p);
    }
}

std::string CLI::Command::what() {
    return "usage:\n" + name + "\n" + description + "";
} 