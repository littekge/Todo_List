#ifndef POSITIONAL
#define POSITIONAL

#include "Argument.h"
namespace CLI {

    class Positional : public Argument {
        public:
            Positional(std::string n, std::string d, int p);
            bool needsData() override;
    };

}

#endif