#include "Task.h"

//constructors
Task::Task() {
    name = "";
    description = "";
    dueDate = 0;
    priority = 0;
}
Task::Task(string n, string d, int date, int pri) {
    name = n;
    description = d;
    dueDate = date;
    priority = pri;
}

ostream& operator<<(ostream& os, const Task& t) {
    os << t.name << setw (20) << t.description << "..." << setw (20) << t.dueDate << setw(10) << t.priority;
    return os;
}