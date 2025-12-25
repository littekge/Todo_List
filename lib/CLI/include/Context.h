#ifndef CONTEXT
#define CONTEXT

#include "Argument.h"

namespace CLI {
    
    class Context {
        private:
            std::unordered_map<Argument, std::string> args;
        public:

    };

} 

#endif