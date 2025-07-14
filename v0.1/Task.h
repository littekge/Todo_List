#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <string>
#include <iostream>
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

Task::Task(string n, string d, int date, int p) {
    name = n;
    description = d;
    dueDate = date;
    priority = p;
}

Task::Task() {
    name = "";
    description = "";
    dueDate = 0;
    priority = 0;
}

ostream& operator<<(ostream& os, const Task& t) {
    os << t.name << setw (20) << t.description << "..." << setw (20) << t.dueDate << setw(10) << t.priority;
    return os;
}


