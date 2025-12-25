#ifndef FLAG
#define FLAG

#include "Argument.h"
namespace CLI {

    class Flag : public Argument {
        public:
            Flag(std::string n, std::string d);
            bool needsData() override;
    };
    
}
#endif