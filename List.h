//header guard
#ifndef LIST
#define LIST

#include "Task.h"
#include "machine.h"
#include "functions.h"
#include <algorithm>

class List {
    public:
        std::string name;
        std::string description;
        std::vector<Task> tasks;
        std::vector<List> subLists;

        //constructors
        List(std::string n, std::string d);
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

        //reporter methods for serializer
        template <typename Reporter> void report(Reporter &reporter) const {
            reporter(name);
            reporter(description);
            reporter(tasks);
            reporter(subLists);
        }
        template <typename Reporter> void report(Reporter &reporter) {
            reporter(name);
            reporter(description);
            reporter(tasks);
            reporter(subLists);
        }


        //display method
        friend std::ostream& operator<<(std::ostream& os, const List& List);
};

#endif
