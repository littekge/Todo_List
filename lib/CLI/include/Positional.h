#ifndef POSITIONAL
#define POSITIONAL

#include "Argument.h"
namespace CLI {

    class Positional : public Argument {
        public:
            Positional();
            Positional(std::string n, std::string d);
            void reset() override;
            bool needsData() override;
    };

}

#endif