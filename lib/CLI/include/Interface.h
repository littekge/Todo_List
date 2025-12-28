#ifndef COMMANDLINE
#define COMMANDLINE

#include "Command.h"
#include <vector>

namespace CLI {

    class Interface {
        private:
            //Commands contained within the CLI
            std::unordered_map<std::string, Command> commands;

            //splits string into vector of arguments
            std::vector<std::string> parse(std::string line);

        public:
            //attempts to execute a command based on the input string
            void execute(std::string input);
          
    };

}


#endif