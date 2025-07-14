#include "List.h"

//constructor
List::List(std::string n, std::string d) {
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
                    throw std::invalid_argument("invalid input: please type a single valid character");
                    break;
                }
            }
        } catch (const std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
        displayOptions();
    }
    sysClear();
}

//displaying options for the List
void List::displayOptions() {
    std::cout << *this << std::endl;
    std::cout << "select an option:" << std::endl;
    std::cout << "add (t)ask" << std::endl;
    std::cout << "add sub(l)ist" << std::endl;
    std::cout << "(o)pen sublist" << std::endl;
    std::cout << "(r)emove task/sublist" << std::endl;
    std::cout << "(e)xit" << std::endl;
}

//adding a task to the vector of the current object
void List::addTask() {
    sysClear();
    std::cout << "enter task name: ";
    std::string n;
    getline(std::cin, n);
    std::cout << "enter task description: ";
    std::string d;
    getline(std::cin, d);
    std::cout << "enter task due date (MM/DD/YYYY): ";

    std::regex dateSyntax("([0-9]|1[0-2]|0[0-9])/([0-2]\\d|3[0-1])/\\d{4}");
    std::string inputDate;
    while (true) {
        getline(std::cin, inputDate); 
        if (!regex_match(inputDate, dateSyntax)) {
            std::cout << "invalid syntax, enter a valid date with the format (MM/DD/YYYY): ";
            continue;
        } else {
            break;
        }
    }
    inputDate.erase(remove(inputDate.begin(), inputDate.end(), '/'), inputDate.end());
    int32_t date = stoi(inputDate);
    std::cout << "enter task priority (higher value = greater priority): ";
    int32_t p;
    while (true) {
        try {
            p = readInt();
            if (p < 0) {
                throw std::invalid_argument("invalid input: entered value must be positive");
            }
            break;
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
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
        std::cout << i << ". " << t << std::endl;
        i++;
    }
    std::cout << "choose a task to remove: ";
    int index;
    while (true) {
        try {
            index = readInt();
            if (index < 0) {
                throw std::invalid_argument("invalid input: entered value must be positive");
            } else if (index > tasks.size()) {
                throw std::invalid_argument("invalid input: entered value exceeds array bounds");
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
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
    }
}

//adds a new sublist
void List::addSubList() {
    sysClear();
    std::cout << "enter list name: ";
    std::string n;
    getline(std::cin, n);
    std::cout << "enter list description: ";
    std::string d;
    getline(std::cin, d);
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
        std::cout << std::to_string(i) << ". " << l.name << std::endl;
        i++;
    }
    while (true) {
        try {
            std::cout << "select a sublist: ";
            int choice;
            choice = readInt();
            if (choice < 0) {
                throw std::invalid_argument("invalid input: entered value must be positive");
            } else if (choice > subLists.size()) {
                throw std::invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (choice == 0) {
                sysClear();
                return;
            }
            subLists[(choice - 1)].menu();
            break;
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
    }
}

//removes a sublist
void List::removeSublist() {
    sysClear();
    int i = 1;
    for (List l : subLists) {
        std::cout << i << ". " << l.name << std::endl;
        i++;
    }
    std::cout << "choose a sublist to remove: ";
    int index;
    while (true) {
        try {
            index = readInt();
            if (index < 0) {
                throw std::invalid_argument("invalid input: entered value must be positive");
            } else if (index > subLists.size()) {
                throw std::invalid_argument("invalid input: entered value exceeds array bounds");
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
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
    }
}

//lets the user choose to remove either a task or sublist
void List::removeItem() {
    sysClear();
    std::cout << "remove (t)ask or (s)ublist?" << std::endl;
    char option;
    while (true) {
        try {
            option = readChar();
            switch (option) {
                case 't': removeTask(); break;
                case 's': removeSublist(); break;
                default: throw std::invalid_argument("invalid input: please type a single valid character");
            }
            sysClear();
            return;
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
    }
}

//overloading << operator to display the List
std::ostream& operator<<(std::ostream& os, const List& l) {
    os << rang::style::bold;
    os << l.name << std::endl;
    os << rang::style::reset;
    os << l.description << std::endl;
    if (l.tasks.size() != 0) {
        os << rang::style::bold;
        os << std::endl << "Tasks:" << std::endl;
        os << rang::style::reset;
        os << rang::style::underline;
        os << std::setw(20) << std::left << "name";
        os << std::setw(20) << std::left << "description";
        os << std::setw(15) << std::left << "due date";
        os << std::setw(15) << std::left << "priority";
        os << rang::style::reset << std::endl;
        for (Task i : l.tasks) {
            os << i << std::endl;
        }
    } 
    if (l.subLists.size() != 0) {
        os << rang::style::bold;
        os << std::endl << "Sublists:" << std::endl;
        os << rang::style::reset;
        os << rang::style::underline;
        os << std::setw(20) << std::left << "name";
        os << std::setw(50) << std::left << "description";
        os << rang::style::reset << std::endl;
        for (List f : l.subLists) {
            if (f.name.size() > 16) {
                os << std::setw (20) << std::left << f.name.substr(0,16) + "...";
            } else {
                os << std::setw (20) << std::left << f.name;
            }
            if (f.description.size() > 46) {
                os << std::setw (50) << std::left << f.description.substr(0,46) + "...";
            } else {
                os << std::setw (50) << std::left << f.description;
            }
            os << std::endl;
        }
    }
    return os;
}




