#ifndef ARGUMENT
#define ARGUMENT

#include <string>
namespace CLI {

    //The Argument class is the base class used to define arguments that each command takes.
    class Argument {
        private:
            //argument name
            std::string name;
            //argument description
            std::string description;
            //desired arugment position in list of args
            int pos;
            //whether or not the argument needs data
            bool nData;
        public:
            //constructor
            Argument(std::string n, std::string d, int p, bool nd);
            //getter methods for arugments
            std::string getName();
            std::string getDescription();
            int getPosition();
            bool needsData() ;
    };

}
#endif