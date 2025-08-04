#include "SaveFile.h"
#include "List.h"
#include "Task.h"
#include "machine.h"
#include <map>

static std::vector<List> lists = {};

/* map containing all possible program commands. each command 
 *
 */
typedef void (*ptr)(void);
const std::map<std::string, ptr> functions = {
    {"delete", },
    {"create", },
    {"display", },
    {"open", },
    {"list", },
    {"listf", },
    {"help", &help}
};

void help() {

}

struct interpreter {
    std::string cmd;
    std::map<std::string, std::string> args;

    void interpret(std::string input) {
        cmd = input.substr(0, input.find(" "));
        if (functions.count(cmd) != 1) throw std::invalid_argument("invalid argument: command not found");
        functions.at(cmd)();
    }
};







//displays the initial menu upon opening the app
void menu() {
    std::cout << rang::fgB::blue << rang::style::bold << "Gabe's Todo List v0.5" << rang::fg::reset << rang::style::reset << std::endl;
    std::cout << "select an option:" << std::endl;
    std::cout << "(n)ew list" << std::endl;
    std::cout << "(o)pen list" << std::endl;
    std::cout << "(r)emove list" << std::endl;
    std::cout << "(d)isplay lists" << std::endl;
    std::cout << "(e)xit" << std::endl;
}

//adding a new List to the all Lists vector
void newList(std::vector<List>& Lists) {
    sysClear();
    std::cout << "enter list name: ";
    std::string n;
    getline(std::cin, n);
    std::cout << "enter list description: ";
    std::string d;
    getline(std::cin, d);
    List l(n, d);
    Lists.push_back(l);
    exitPrompt("list successfully added, press enter to continue");
    sysClear();
}

//displays all Lists sequentially
void displayLists(const std::vector<List>& Lists) {
    sysClear();
    for (List l : Lists) {
        std::cout << l << std::endl;
    }
}

//Lists all loaded Lists with numbers
void ListLists(const std::vector<List>& Lists) {
    sysClear();
    int i = 1;
    for (List l : Lists) {
        std::cout << std::to_string(i) << ". " << l.name << std::endl;
        i++;
    }
}

//opens a selected List
void openList(std::vector<List>& Lists) {
    ListLists(Lists);
    while (true) {
        try {
            std::cout << "select a List: ";
            int choice;
            choice = readInt();
            if (choice < 0) {
                throw std::invalid_argument("invalid input: entered value must be positive");
            } else if (choice > Lists.size()) {
                throw std::invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (choice == 0) {
                sysClear();
                return;
            }
            Lists[(choice - 1)].menu();
            break;
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
    }
}

//removes a list at a specified index
void removeList(std::vector<List>& Lists) {
    ListLists(Lists);
    int index;
    while (true) {
        try {
            std::cout << "choose a list to remove: ";
            index = readInt();
            if (index < 0) {
                throw std::invalid_argument("invalid input: entered value must be positive");
            } else if (index > Lists.size()) {
                throw std::invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (index == 0) {
                sysClear();
                return;
            } else if (confirmRemoval()) {
                Lists.erase(Lists.begin() + index);
                exitPrompt("list successfully removed, press enter to continue");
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

int main(int argc, char **argv){
    std::string directory = getPath(argv[0]); //program full path + name of binary file
    sysClear();
    std::vector<List> allLists = {};
    SaveFile s(directory + "data.bin");
    try {
        s.read(allLists);
    } catch (const std::exception &b) {
        std::cout << b.what() << std::endl;;
    }
    //menu display and navigation
    char option;
    bool exit = false;
    menu();
    while(exit == false) {
        try {
            option = readChar();
            switch (option) {
                case 'n': {
                    newList(allLists);
                    break;
                }
                case 'o': {
                    openList(allLists);
                    break;
                }
                case 'r': {
                    removeList(allLists);
                    break;
                }
                case 'd': {
                    displayLists(allLists);
                    break;
                }
                case 'e': {
                    exit = true;
                    sysClear();
                    break;
                }
                case 'p': {
                    s.printBuffer();
                    break;
                }
                default: {
                    throw std::invalid_argument("invalid input: please type a single valid character");
                    break;
                }
            }
            
        } catch (const std::invalid_argument& e) {
            std::cout << e.what() << std::endl;
            continue;
        }
        menu();
    }
    sysClear();

    //saving Lists
    s.write(allLists);
    return 0;
}