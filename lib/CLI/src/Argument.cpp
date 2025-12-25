#include "Argument.h"

std::string CLI::Argument::getName() {
    return name;
}

std::string CLI::Argument::getDescription() {
    return description;
}

int CLI::Argument::getPos() {
    return pos;
}