#include "List.h"

//constructor
List::List(string n, string d) {
    name = n;
    description = d;
    tasks = {};
    subLists = {};
}

//default constructor
List::List() {
    name = "";
    description = "";
    tasks = {};
    subLists = {};
}

//UI for the individual List
void List::menu() {
    char option;
    bool exit = false;
    sysClear();
    displayOptions();
    while(exit == false) {
        try {
            option = readChar();
            switch (option) {
                case 't': {
                    addTask();
                    break;
                }            
                case 'r': {
                    removeItem();
                    break;
                }
                case 'l': {
                    addSubList();
                    break;
                }
                case 'o': {
                    openSubList();
                    break;
                }
                case 'e': {
                    exit = true;
                    sysClear();
                    break;
                }
                default: {
                    throw invalid_argument("invalid input: please type a single valid character");
                    break;
                }
            }
        } catch (const invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
        displayOptions();
    }
    sysClear();
}

//displaying options for the List
void List::displayOptions() {
    cout << *this << endl;
    cout << "select an option:" << endl;
    cout << "add (t)ask" << endl;
    cout << "add sub(l)ist" << endl;
    cout << "(o)pen sublist" << endl;
    cout << "(r)emove task/sublist" << endl;
    cout << "(e)xit" << endl;
}

//adding a task to the vector of the current object
void List::addTask() {
    sysClear();
    cout << "enter task name: ";
    string n;
    getline(cin, n);
    cout << "enter task description: ";
    string d;
    getline(cin, d);
    cout << "enter task due date (MM/DD/YYYY): ";

    regex dateSyntax("([0-9]|1[0-2]|0[0-9])/([0-2]\\d|3[0-1])/\\d{4}");
    string inputDate;
    while (true) {
        getline(cin, inputDate); 
        if (!regex_match(inputDate, dateSyntax)) {
            cout << "invalid syntax, enter a valid date with the format (MM/DD/YYYY): ";
            continue;
        } else {
            break;
        }
    }
    inputDate.erase(remove(inputDate.begin(), inputDate.end(), '/'), inputDate.end());
    int date = stoi(inputDate);
    cout << "enter task priority (higher value = greater priority): ";
    int p;
    while (true) {
        try {
            p = readInt();
            if (p < 0) {
                throw invalid_argument("invalid input: entered value must be positive");
            }
            break;
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
    Task newTask(n, d, date, p);
    tasks.push_back(newTask);
    exitPrompt("task successfully added, press enter to continue");
    sysClear();
}

//removes a task from the List
void List::removeTask() {
    sysClear();
    int i = 1;
    for (Task t : tasks) {
        cout << i << ". " << t << endl;
        i++;
    }
    cout << "choose a task to remove: ";
    int index;
    while (true) {
        try {
            index = readInt();
            if (index < 0) {
                throw invalid_argument("invalid input: entered value must be positive");
            } else if (index > tasks.size()) {
                throw invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (index == 0) {
                sysClear();
                return;
            } else if (confirmRemoval()) {
                tasks.erase(tasks.begin() + index); 
                exitPrompt("task successfully removed, press enter to continue");
                sysClear();
                return;
            } else {
                sysClear();
                return;
            }
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}

//adds a new sublist
void List::addSubList() {
    sysClear();
    cout << "enter list name: ";
    string n;
    getline(cin, n);
    cout << "enter list description: ";
    string d;
    getline(cin, d);
    List l(n, d);
    subLists.push_back(l);
    exitPrompt("sublist successfully added, press enter to continue");
    sysClear();
}

//opens a selected List
void List::openSubList() {
    sysClear();
    int i = 1;
    for (List l : subLists) {
        cout << to_string(i) << ". " << l.name << endl;
        i++;
    }
    while (true) {
        try {
            cout << "select a sublist: ";
            int choice;
            choice = readInt();
            if (choice < 0) {
                throw invalid_argument("invalid input: entered value must be positive");
            } else if (choice > subLists.size()) {
                throw invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (choice == 0) {
                sysClear();
                return;
            }
            subLists[(choice - 1)].menu();
            break;
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}

//removes a sublist
void List::removeSublist() {
    sysClear();
    int i = 1;
    for (List l : subLists) {
        cout << i << ". " << l.name << endl;
        i++;
    }
    cout << "choose a sublist to remove: ";
    int index;
    while (true) {
        try {
            index = readInt();
            if (index < 0) {
                throw invalid_argument("invalid input: entered value must be positive");
            } else if (index > subLists.size()) {
                throw invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (index == 0) {
                sysClear();
                return;
            } else if (confirmRemoval()) {
                subLists.erase(subLists.begin() + index); 
                exitPrompt("sublist successfully removed, press enter to continue");
                sysClear();
                return;
            } else {
                sysClear();
                return;
            }
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}

//lets the user choose to remove either a task or sublist
void List::removeItem() {
    sysClear();
    cout << "remove (t)ask or (s)ublist?" << endl;
    char option;
    while (true) {
        try {
            option = readChar();
            switch (option) {
                case 't': removeTask(); break;
                case 's': removeSublist(); break;
                default: throw invalid_argument("invalid input: please type a single valid character");
            }
            sysClear();
            return;
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}

//overloading << operator to display the List
ostream& operator<<(ostream& os, const List& l) {
    os << style::bold;
    os << l.name << endl;
    os << style::reset;
    os << l.description << endl;
    if (l.tasks.size() != 0) {
        os << style::bold;
        os << endl << "Tasks:" << endl;
        os << style::reset;
        os << style::underline;
        os << setw(20) << left << "name";
        os << setw(20) << left << "description";
        os << setw(15) << left << "due date";
        os << setw(15) << left << "priority";
        os << style::reset << endl;
        for (Task i : l.tasks) {
            os << i << endl;
        }
    } 
    if (l.subLists.size() != 0) {
        os << style::bold;
        os << endl << "Sublists:" << endl;
        os << style::reset;
        os << style::underline;
        os << setw(20) << left << "name";
        os << setw(50) << left << "description";
        os << style::reset << endl;
        for (List f : l.subLists) {
            if (f.name.size() > 16) {
                os << setw (20) << left << f.name.substr(0,16) + "...";
            } else {
                os << setw (20) << left << f.name;
            }
            if (f.description.size() > 46) {
                os << setw (50) << left << f.description.substr(0,46) + "...";
            } else {
                os << setw (50) << left << f.description;
            }
            os << endl;
        }
    }
    return os;
}




