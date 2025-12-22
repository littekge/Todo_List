#ifndef ICOMMAND
#define ICOMMAND

#include <vector>
#include <unordered_map>
namespace CLI {

    class iCommand {
        protected:
            std::string name;
            std::string description;
            std::function<void(void)> funct; 
            std::unordered_map<std::string, std::unique_ptr<iArgument>> args;
            virtual void reset() = 0;
        public:
            virtual void add(iArgument& arg);
            virtual void run(std::vector<std::string> inputArgs) = 0;
            virtual std::string what() = 0;
    };

}

#endif