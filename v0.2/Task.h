#include "List.h"
using namespace std;

class Task : public List {
    private:
        int dueDate;
        int priority;
        using List::addSublist;
        using List::addTask;
        using List::remove;
    public:
        //constructors
        Task();
        Task(string n, string d, int date, int pri);

        //display method
        friend ostream& operator<<(ostream& os, const Task& t);

        friend class Serializable;
};


