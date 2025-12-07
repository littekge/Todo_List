#ifndef COMMAND
#define COMMAND

#include <string>
#include <memory>
#include <functional>
#include <stdexcept>

/*---------- ARGUMENTS ----------*/
class iArgument {
    protected:
        bool needsData_;
    public:
        bool enable;
        std::string name;
        std::string data;
        virtual bool needsData() = 0;
        virtual void reset() = 0;
};

class Argument : public iArgument {
    public:
        Argument();
        Argument(std::string n, bool nd);
        void reset() override;
        bool needsData() override;
};



/*---------- COMMANDS ----------*/
class iCommand {
    public:
        std::string name;
        std::string description;
        std::function<void(void)> funct; 
        std::unordered_map<std::string, std::unique_ptr<iArgument>> args;
        virtual void run(std::vector<std::string> inputArgs) = 0;
        virtual void reset() = 0;
        virtual std::string what() = 0;
};

class Command : public iCommand {
    public:
        Command();
        Command(std::string n, std::string d, std::function<void(void)> f, std::unordered_map<std::string, std::unique_ptr<iArgument>> a);

        void run(std::vector<std::string> inputArgs) override;
        void reset() override;
        std::string what() override;
};

#endif