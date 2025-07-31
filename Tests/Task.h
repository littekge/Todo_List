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

class Task {
    public:
        //attributes
        std::string name;
        std::string description;
        //int32_t dueDate;
        int32_t priority;
        char bingus;

        //constructor
        Task(std::string n, std::string d, int32_t p, char b);
        Task();

        //reporter methods for serializer
        template <typename Reporter> void report(Reporter &reporter) {
            reporter(name, 1);
            reporter(description, 2);
            //reporter(dueDate, 3);
            reporter(priority, 4);
            reporter(bingus, 5);
        }

        //display method
        friend std::ostream& operator<<(std::ostream& os, const Task& t);
};

#endif




