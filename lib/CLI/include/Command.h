#ifndef COMMAND
#define COMMAND

#include "Argument.h"
#include "Context.h"

#include <string>
#include <memory>
#include <functional>
#include <stdexcept>


namespace CLI {

    class Command {
        private:
            std::string name;
            std::string description;
            std::function<void(Context ctx)> funct; 
            std::unordered_map<std::string, std::unique_ptr<Argument>> metadata;
            void reset();
        public:
            Command();
            Command(std::string n, std::string d, std::function<void(Context ctx)> f);

            void add(Argument& arg);
            void run(std::vector<std::string> inputArgs);
            std::string what();
    };
    
}

#endif