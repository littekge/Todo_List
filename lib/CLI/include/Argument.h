#ifndef ARGUMENT
#define ARGUMENT

#include "iArgument.h"

class Argument : public iArgument {
    public:
        Argument();
        Argument(std::string n, bool nd);
        void reset() override;
        bool needsData() override;
};
#endif