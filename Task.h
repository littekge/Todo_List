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
        int32_t dueDate;
        int32_t priority;

        //constructor
        Task(std::string n, std::string d, int32_t date, int32_t p);
        Task();

        //reporter method for serializer
        template <typename Reporter> void report(Reporter &reporter) {
            reporter(name, 1);
            reporter(description, 2);
            reporter(dueDate, 3);
            reporter(priority, 4);
        }

        //display method
        friend std::ostream& operator<<(std::ostream& os, const Task& t);
};

#endif




