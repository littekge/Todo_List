#include "Serializer.h"
#include "List.h"
#include "Task.h"
#include "machine.h"

using namespace std;
using namespace rang;

//displays the initial menu upon opening the app
void menu(vector<List>& Lists) {
    cout << fgB::blue << style::bold << "Gabe's Todo List v0.3" << fg::reset << style::reset << endl;
    cout << "select an option:" << endl;
    cout << "(n)ew list" << endl;
    cout << "(o)pen list" << endl;
    cout << "(r)emove list" << endl;
    cout << "(d)isplay lists" << endl;
    cout << "(e)xit" << endl;
}

//adding a new List to the all Lists vector
void newList(vector<List>& Lists) {
    sysClear();
    cout << "enter list name: ";
    string n;
    getline(cin, n);
    cout << "enter list description: ";
    string d;
    getline(cin, d);
    List l(n, d);
    Lists.push_back(l);
    exitPrompt("list successfully added, press enter to continue");
    sysClear();
}

//displays all Lists sequentially
void displayLists(vector<List>& Lists) {
    sysClear();
    for (List l : Lists) {
        cout << l << endl;
    }
}

//Lists all loaded Lists with numbers
void ListLists(vector<List>& Lists) {
    sysClear();
    int i = 1;
    for (List l : Lists) {
        cout << to_string(i) << ". " << l.name << endl;
        i++;
    }
}

//opens a selected List
void openList(vector<List>& Lists) {
    ListLists(Lists);
    while (true) {
        try {
            cout << "select a List: ";
            int choice;
            choice = readInt();
            if (choice < 0) {
                throw invalid_argument("invalid input: entered value must be positive");
            } else if (choice > Lists.size()) {
                throw invalid_argument("invalid input: entered value exceeds array bounds");
            } else if (choice == 0) {
                sysClear();
                return;
            }
            Lists[(choice - 1)].menu();
            break;
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}

//removes a list at a specified index
void removeList(vector<List>& Lists) {
    ListLists(Lists);
    int index;
    while (true) {
        try {
            cout << "choose a list to remove: ";
            index = readInt();
            if (index < 0) {
                throw invalid_argument("invalid input: entered value must be positive");
            } else if (index > Lists.size()) {
                throw invalid_argument("invalid input: entered value exceeds array bounds");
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
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}

int main() {
    //loading Lists
    vector<List> allLists = {};
    Serializer s("data.bin");
    try {
        s.deserialize(allLists);
    } catch (const bad_alloc &b) {}
    //menu display and navigation
    char option;
    bool exit = false;
    sysClear();
    menu(allLists);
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
                default: {
                    throw invalid_argument("invalid input: please type a single valid character");
                    break;
                }
            }
            
        } catch (const invalid_argument& e) {
            cout << e.what() << endl;
            continue;
        }
        menu(allLists);
    }
    sysClear();

    //saving Lists
    s.serialize(allLists);
    return 0;
}