#include "Task.h"

//constructors
List::List(string n, string d) {
    name = n;
    description = d;
    content = {};
}
List::List() {
    name = "";
    description = "";
    content = {};
}

//destructor
List::~List() {
    for (auto l : content) {
        delete l;
    }
}

//getters
string List::getName() {
    return name;
}
string List::getDescription() {
    return description;
}

//setters
void List::setName(string n) {
    name = n;
}
void List::setDescription(string d) {
    description = d;
}

//content vector management
void List::addSublist(string n, string d) {
    content.push_back(new List(n, d));
}
void List::addTask(string n, string d, int date, int pri) {
    content.push_back(new Task(n, d, date, pri));
}

//overloading << operator to display the List
ostream& operator<<(ostream& os, const List& l) {
    os << l.name << endl << l.description << endl;
    for (List* i : l.content) {
        os << i << endl;
    }
    return os;
}