#include "Task.h"

//constructor
Task::Task(std::string n, std::string d, int32_t date, int32_t p) {
    name = n;
    description = d;
    dueDate = date;
    priority = p;
}

//default constructor
Task::Task() {
    name = "";
    description = "";
    dueDate = 0;
    priority = 0;
}