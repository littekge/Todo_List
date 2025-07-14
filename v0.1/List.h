#include "Task.h"
using namespace std;

class List {
    public:
        string name;
        string description;
        vector<Task> tasks;

        //constructors
        List(string n, string d);
        List();

        //menu
        void menu();
        void displayOptions();

        //task modification methods
        void addTask();
        void removeTask();

        //display method
        friend ostream& operator<<(ostream& os, const List& List);
};

//constructor
List::List(string n, string d) {
    name = n;
    description = d;
    tasks = {};
}

List::List() {
    name = "";
    description = "";
    tasks = {};
}

//adding a task to the vector of the current object
void List::addTask() {
    cout << "enter task name: ";
    string n;
    cin >> n;
    cout << "enter task description: ";
    string d;
    cin >> d;
    cout << "enter task due date(MM/DD/YYYY): ";
    int date;
    cin >> date;
    cout << "enter task priority (higher value = greater priority): ";
    int p;
    cin >> p;
    Task newTask(n, d, date, p);
    tasks.push_back(newTask);
}

//removes a task from the List
void List::removeTask() {
    cout << *this;
    cout << "choose a task to remove: ";
    int index;
    cin >> index;
    tasks.erase(tasks.begin() + index); 
}

//overloading << operator to display the List
ostream& operator<<(ostream& os, const List& l) {
    os << l.name << endl << l.description << endl;
    for (Task i : l.tasks) {
        os << i << endl;
    }
    return os;
}

//displaying options for the List
void List::displayOptions() {
    cout << *this << endl;
    cout << "select an option:" << endl;
    cout << "add task (1)" << endl;
    cout << "remove task (2)" << endl;
    cout << "exit (3)" << endl;
}

//UI for the individual List
void List::menu() {
    while(true) {
        system("clear");
        displayOptions();
        int option;
        cin >> option;
        system("clear");
        switch (option) {
            case 1: {
                addTask();
                continue;
            }            
            case 2: {
                removeTask();
                continue;
            }
            case 3: {
                break;
            }
        }
        break;
    }
}


