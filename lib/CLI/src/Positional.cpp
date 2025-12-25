#include "Positional.h"

CLI::Positional::Positional(std::string n, std::string d, int p) {
    name = n;
    description = d;
    pos = p;
}

bool CLI::Positional::needsData() {
    return false; 
}

