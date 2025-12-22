#ifndef ARGUMENT
#define ARGUMENT

#include "iArgument.h"
namespace CLI {

    class Argument : public iArgument {
        public:
            Argument();
            Argument(std::string n, bool nd);
            void reset() override;
            bool needsData() override;
    };
    
}
#endif