#include "Serializable.h"
using namespace std;

//displays the initial menu upon opening the app
void menu(vector<List>& Lists) {
    cout << "Gabe's Todo List v0.1" << endl;
    cout << "select an option:" << endl;
    cout << "new List (1)" << endl;
    cout << "open List (2)" << endl;
    cout << "display Lists (3)" << endl;
    cout << "exit (4)" << endl;
}

//adding a new List to the all Lists vector
void newList(vector<List>& Lists) {
    cout << "enter List name: ";
    string n;
    getline(cin, n);
    getline(cin, n);
    cout << "enter List description: ";
    string d;
    getline(cin, d);
    List l(n, d);
    Lists.push_back(l);
}

//displays all Lists sequentially
void displayLists(vector<List>& Lists) {
    for (List l : Lists) {
        cout << l << endl;
    }
}

//Lists all loaded Lists with numbers
void ListLists(vector<List>& Lists) {
    int i = 1;
    for (List l : Lists) {
        cout << to_string(i) << ". " << l.name << endl;
        i++;
    }
}

//opens a selected List
void openList(vector<List>& Lists) {
    ListLists(Lists);
    cout << "select a List: ";
    int choice;
    cin >> choice;
    Lists[(choice - 1)].menu();
}

int main() {
    //loading Lists
    vector<List> allLists = {};
    ifstream infile("data.bin", ios::binary);
    Serializable::deserialize(infile, allLists);
    infile.close();
    
    //menu display and navigation
    while (true) {
        menu(allLists);
        int option;
        cin >> option;
        system("clear");
        switch (option) {
            case 1: {
                newList(allLists);
                system("clear");
                continue;
            }
            case 2: {
                openList(allLists);
                system("clear");
                continue;
            }
            case 3: {
                displayLists(allLists);
                continue;
            }
            case 4: break;
            default: break;
        }
        break;
    }

    //saving Lists
    ofstream outfile("data.bin", ios::binary);
    Serializable::serialize(outfile, allLists);
    outfile.close();
    return 0;
}