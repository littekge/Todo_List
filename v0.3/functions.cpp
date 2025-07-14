#include "functions.h"

using namespace std;

//reads a single character fron cin
char readChar() {
    while(true) {
        string input;
        cin >> input;
        cin.ignore(INT_MAX, '\n');
        if (input.length() == 1) {
            return *const_cast<char*>(input.c_str());
        } else {
            throw invalid_argument("invalid input: please type a single valid character");
        }
    }
}

int readInt() {
    int input;
    cin >> input;
    cin.ignore(INT_MAX, '\n');
    if (cin.fail()) {
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        throw invalid_argument("invalid input: please type a valid integer value");
    }
    return input;
}

void exitPrompt(string s) {
    cout << s;
    cin.ignore(INT_MAX, '\n');
}

bool confirmRemoval() {
    cout << "confirm removal? deleted data cannot be recovered (y/n)" << endl;
    char option;
    while (true) {
        try {
            option = readChar();
            switch (option) {
                case 'y': {
                    return true;
                }
                case 'n': {
                    return false;
                }
                default: {
                    throw invalid_argument("invalid input: please type a single valid character");
                }
            }
            break;
        } catch (invalid_argument &e) {
            cout << e.what() << endl;
            continue;
        }
    }
}