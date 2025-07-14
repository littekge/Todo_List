//header guard
#ifndef TASK
#define TASK

#include <cstdio>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <string>
#include <iostream>
#include <climits>
#include <regex>
#include "rang.hpp"

using namespace std;

class Task {
    public:
        //attributes
        string name;
        string description;
        int dueDate;
        int priority;

        //constructor
        Task(string n, string d, int date, int p);
        Task();

        //display method
        friend ostream& operator<<(ostream& os, const Task& t);
};

#endif




