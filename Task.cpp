#include "Task.h"

//constructor
Task::Task(std::string n, std::string d, int date, int p) {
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

//reporter method for serializer
template <typename Reporter>
void Task::report(Reporter &reporter) {
    reporter(1, name);
    reporter(2, description);
    reporter(3, dueDate);
    reporter(4, priority);
}

//display method
std::ostream& operator<<(std::ostream& os, const Task& t) {
    if (t.name.size() > 16) {
        os << std::setw (20) << std::left << t.name.substr(0,16) + "...";
    } else {
        os << std::setw (20) << std::left << t.name;
    }
    if (t.description.size() > 16) {
        os << std::setw (20) << std::left << t.description.substr(0,16) + "...";
    } else {
        os << std::setw (20) << std::left << t.description;
    }
    os << std::setw(15) << std::left << std::to_string((t.dueDate / 1000000) % 100) + '/' + std::to_string((t.dueDate / 10000) % 100) + '/' + std::to_string(t.dueDate % 10000);
    os << std::setw(15) << std::left << t.priority;
    return os;
}