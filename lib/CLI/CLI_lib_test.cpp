#include "Interface.h"
#include <iostream>

int main() {

    CLI::Interface i;

    CLI::Command c = CLI::Command("test", "description", [](CLI::Context ctx){
        std::cout << "command called";

    });

    i.registerCommand(c);

    i.execute("test");
    
    std::cout << i.what("test");
    
    return 0;
}