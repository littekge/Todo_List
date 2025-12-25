#ifndef COMMANDLINE
#define COMMANDLINE

#include "Command.h"

namespace CLI {

    class Interface {
        private:
            //Commands contained within the CLI
            std::unordered_map<std::string, Command> commands;

            //splits string into vector of arguments
            std::vector<std::string> parse(std::string line);

        public:
            void execute(std::string input);
          
    };

}


#endif