#include "Context.h"

CLI::Context::Context() {
    args = std::unordered_map<std::string, std::string>();
}

void CLI::Context::add(Argument a, std::string data) {
    args[a.getName()] = data;
}

bool CLI::Context::exists(std::string s) {
    return args.count(s) == 1;
}

std::string CLI::Context::access(std::string s) {
    if (exists(s)) {
        return args[s];
    } else {
        throw std::runtime_error("No such argument " + s + " exists in this context");
    }
}