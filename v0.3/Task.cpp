#include "Task.h"

//constructor
Task::Task(string n, string d, int date, int p) {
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

//display method
ostream& operator<<(ostream& os, const Task& t) {
    if (t.name.size() > 16) {
        os << setw (20) << left << t.name.substr(0,16) + "...";
    } else {
        os << setw (20) << left << t.name;
    }
    if (t.description.size() > 16) {
        os << setw (20) << left << t.description.substr(0,16) + "...";
    } else {
        os << setw (20) << left << t.description;
    }
    os << setw(15) << left << to_string((t.dueDate / 1000000) % 100) + '/' + to_string((t.dueDate / 10000) % 100) + '/' + to_string(t.dueDate % 10000);
    os << setw(15) << left << t.priority;
    return os;
}