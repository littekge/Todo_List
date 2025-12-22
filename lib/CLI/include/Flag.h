#ifndef FLAG
#define FLAG

#include "Argument.h"

namespace CLI {

    class Flag : public Argument {
        public:
            Flag();
            Flag(std::string n, std::string d);
            void reset() override;
            bool needsData() override;
    };
    
}
#endif