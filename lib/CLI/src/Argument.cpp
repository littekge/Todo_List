#include "Argument.h"

CLI::Argument::Argument(std::string n, std::string d, int p, bool nd) {
    name = n;
    description = d;
    pos = p;
    nData = nd;
}


std::string CLI::Argument::getName() {
    return name;
}

std::string CLI::Argument::getDescription() {
    return description;
}

int CLI::Argument::getPosition() {
    return pos;
}

bool CLI::Argument::needsData() {
    return nData;
}