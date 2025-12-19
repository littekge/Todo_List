#ifndef COMMAND
#define COMMAND

#include "iCommand.h"
#include "iArgument.h"

#include <string>
#include <memory>
#include <functional>
#include <stdexcept>

class Command : public iCommand {
    public:
        Command();
        Command(std::string n, std::string d, std::function<void(void)> f, std::unordered_map<std::string, std::unique_ptr<iArgument>> a);

        void run(std::vector<std::string> inputArgs) override;
        void reset() override;
        std::string what() override;
};

#endif