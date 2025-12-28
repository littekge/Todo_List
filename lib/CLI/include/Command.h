#ifndef COMMAND
#define COMMAND

#include "Argument.h"
#include "Context.h"

#include <string>
#include <functional>
#include <stdexcept>
#include <unordered_map>
#include <set>

namespace CLI {

    //Defines a commmand to be stored in the interface.
    class Command {
        private:
            //command metadata
            std::string name;
            std::string description;
            //user-defined function that the command will run. The context object lets the command know what arugments the user specified.
            std::function<void(Context ctx)> funct; 
            //unordered map holding pointers to command metadata referenced by the argument name.
            std::unordered_map<std::string, Argument> args;
            std::unordered_map<int, Argument*> pos_ref;

            void addArgument(Argument a);
            
        public:
            //constructor(s)
            Command(std::string n, std::string d, std::function<void(Context ctx)> f);
            
            //runs the command in the provided context
            void run(Context ctx) const;

            //check if the command has a specified argument
            bool hasArg(std::string s) const;
            bool hasArg(int p) const;
            
            //addition methods
            void add_option(std::string n, std::string d);
            void add_flag(std::string n, std::string d);
            void add_positional(std::string n, std::string d, int p);

            void eraseArg(std::string s);
            void eraseArg(int p);

            Argument getArg(std::string s) const;
            Argument getArg(int p) const;

            //outputs command metadata as a string
            std::string what();
    };
    
}

#endif