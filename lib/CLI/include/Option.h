#ifndef OPTION
#define OPTION

#include "Argument.h"
namespace CLI {

    class Option : public Argument {
        public:
            Option();
            Option(std::string n, std::string d);
            void reset() override;
            bool needsData() override;
    };

}

#endif