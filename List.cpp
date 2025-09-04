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
    Task newTask(n, d, 
        date,
         p);
    tasks.push_back(newTask);
    exitPrompt("task successfully added, press enter to continue");
    sysClear();
}

//removes a task from the List
void List::removeTask() {
    sysClear();
    int i = 1;
    
    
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





