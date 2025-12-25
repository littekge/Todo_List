#ifndef ARGUMENT
#define ARGUMENT

#include <string>
namespace CLI {

    class Argument {
        protected:
            std::string name;
            std::string description;
            int pos;
        public:
            std::string data;
            bool enable;
            
            std::string getName();
            std::string getDescription();
            int getPos();

            virtual bool needsData() = 0;
            virtual void reset() = 0;
    };

}
#endif