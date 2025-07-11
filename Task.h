//header guard
#ifndef TASK
#define TASK

#include <cstdio>
#include <cstddef>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <string>
#include <iostream>
#include <climits>
#include <regex>
#include "functions.h"
#include "rang.hpp"

class Task {
    public:
        //attributes
        std::string name;
        std::string description;
        int dueDate;
        int priority;

        //constructor
        Task(std::string n, std::string d, int date, int p);
        Task();

        //reporter method for serializer
        template <typename Reporter> void report(Reporter &reporter) const {
            reporter(name);
            reporter(description);
            reporter(dueDate);
            reporter(priority);
        }

        //display method
        friend std::ostream& operator<<(std::ostream& os, const Task& t);
};

#endif




