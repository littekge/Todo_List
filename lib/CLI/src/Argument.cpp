#include "Argument.h"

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
