#ifndef COMMAND
#define COMMAND

#include "iCommand.h"
#include "iArgument.h"

#include <string>
#include <memory>
#include <functional>
#include <stdexcept>


namespace CLI {

    class Command : public iCommand {
        private:
            void reset() override;
        public:
            Command();
            Command(std::string n, std::string d, std::function<void(void)> f);

            void add(iArgument& arg) override;
            void run(std::vector<std::string> inputArgs) override;
            std::string what() override;
    };
    
}

#endif