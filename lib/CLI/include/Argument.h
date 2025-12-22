#ifndef ARGUMENT
#define ARGUMENT

#include <string>
namespace CLI {

    class Argument {
        protected:
            bool needsData_;
        public:
            std::string name;
            std::string description;
            std::string data;
            bool enable;
            int pos;
            virtual bool needsData() = 0;
            virtual void reset() = 0;
    };

}
#endif