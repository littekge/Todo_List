#include "Context.h"

CLI::Context::Context() {
    args = std::unordered_map<std::string, std::string>();
}

void CLI::Context::add(Argument a, std::string data) {
    args.insert({a.getName(), data});
    pos_ref.insert({a.getPosition(), &args.at(a.getName())});
}
void CLI::Context::add(Argument a) {
    args.insert({a.getName(), ""});
    pos_ref.insert({a.getPosition(), &args.at(a.getName())});
}

bool CLI::Context::exists(std::string s) const {
    return args.count(s) == 1;
}

bool CLI::Context::exists(int p) const {
    return pos_ref.count(p) == 1;
}

std::string CLI::Context::access(std::string s) const {
    if (exists(s)) {
        return args.at(s);
    } else {
        throw std::runtime_error("Error: no such argument \"" + s + "\" exists in this context");
    }
}

std::string CLI::Context::access(int p) const {
    if (exists(p)) {
        return *pos_ref.at(p);
    } else {
        throw std::runtime_error("Error: no such argument at position " + std::to_string(p) + " exists in this context");
    }
}