#include "Flag.h"

CLI::Flag::Flag() = default;

CLI::Flag::Flag(std::string n, std::string d) {
    name = n;
    description = d;
    enable = false;
}

bool CLI::Flag::needsData() {
    return needsData_; 
}

void CLI::Flag::reset() {
    enable = false;
    data = "";
}
