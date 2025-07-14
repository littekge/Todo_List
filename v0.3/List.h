//header guard
#ifndef LIST
#define LIST

#include "Task.h"
#include "machine.h"
#include "functions.h"
#include <algorithm>

using namespace std;
using namespace rang;

class List {
    public:
        string name;
        string description;
        vector<Task> tasks;
        vector<List> subLists;

        //constructors
        List(string n, string d);
        List();

        //menu
        void menu();
        void displayOptions();

        //task modification methods
        void addTask();
        void removeTask();
        
        //sublist modification methods
        void addSubList();
        void openSubList();
        void removeSublist();

        //object modification methods
        void removeItem();

        //display method
        friend ostream& operator<<(ostream& os, const List& List);
};

#endif
