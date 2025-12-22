#include "Argument.h"

CLI::Argument::Argument() = default;

CLI::Argument::Argument(std::string n, bool nd) {
    name = n;
    needsData_ = nd;
    enable = false;
    data = "";
}

bool CLI::Argument::needsData() {
    return needsData_; 
}

void CLI::Argument::reset() {
    enable = false;
    data = "";
}
