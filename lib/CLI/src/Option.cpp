#include "Option.h"

CLI::Option::Option(std::string n, std::string d) {
    name = n;
    description = d;
    pos = 0;
}

bool CLI::Option::needsData() {
    return true; 
}