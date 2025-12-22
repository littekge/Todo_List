#ifndef IARGUMENT
#define IARGUMENT

#include <string>
namespace CLI {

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

}
#endif