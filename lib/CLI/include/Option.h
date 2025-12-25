#ifndef OPTION
#define OPTION

#include "Argument.h"
namespace CLI {

    class Option : public Argument {
        public:
            Option(std::string n, std::string d);
            bool needsData() override;
    };

}

#endif