#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;


class List {
    protected:
        string name;
        string description;
    private: 
        vector<List*> content;
    public:
        //constructors
        List(string n, string d);
        List();

        //destructor
        ~List();

        //getters and setters for standard variables
        string getName();
        string getDescription();
        void setName(string n);
        void setDescription(string d);

        //methods for content vector
        void addSublist(string n, string d);
        void addTask(string n, string d, int date, int pri);
        void remove(int i);

        //display method
        friend ostream& operator<<(ostream& os, const List& List);

        friend class Serializable;
};