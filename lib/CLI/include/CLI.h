#ifndef COMMANDLINE
#define COMMANDLINE

#include "Command.h"

class CLI {
    private:
        // Commands contained within the CLI
        std::unordered_map<std::string, std::unique_ptr<iCommand>> commands;


        std::vector<std::string> parse(std::string line);

    public:
        void execute(std::string input);
        
};



#endif