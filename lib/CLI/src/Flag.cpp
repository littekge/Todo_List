#include "Flag.h"

CLI::Flag::Flag(std::string n, std::string d) {
    name = n;
    description = d;
    pos = 0;
}

bool CLI::Flag::needsData() {
    return false; 
}