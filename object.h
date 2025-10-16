#ifndef OBJECT
#define OBJECT
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>


class object {
    protected:
        std::unordered_map<std::string, std::string> data;
    public:
        std::string name;
        std::string description;
        std::vector<std::unique_ptr<object>> children;

        template <class Archive> void serialize(Archive & ar, const unsigned int version) {
            ar & name;
            ar & description;
            ar & data;
            ar & children;
        }
};

#endif


/*
desired data structure:
everything is recursive, only need lowest level of implementation

object
    object
        object
            task

object - generic container
    list - has vector of tasks



*/