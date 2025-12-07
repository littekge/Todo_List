#ifndef CLI
#define CLI
#include <memory>
#include <functional>
#include "command.h"

class CLI {
    std::unordered_map<std::string, std::unique_ptr<iCommand>> commands;
    

};



#endif