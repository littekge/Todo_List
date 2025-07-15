#include "functions.h"

//reads a single character fron cin
char readChar() {
    while(true) {
        std::string input;
        std::cin >> input;
        std::cin.ignore(INT_MAX, '\n');
        if (input.length() == 1) {
            return *const_cast<char*>(input.c_str());
        } else {
            throw std::invalid_argument("invalid input: please type a single valid character");
        }
    }
}

//reads an integer from cin
int readInt() {
    int input;
    std::cin >> input;
    std::cin.ignore(INT_MAX, '\n');
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(INT_MAX, '\n');
        throw std::invalid_argument("invalid input: please type a valid integer value");
    }
    return input;
}

//displays a message s and then waits for the user to press enter
void exitPrompt(std::string s) {
    std::cout << s;
    std::cin.ignore(INT_MAX, '\n');
}

//prompts the user to confirm the removal of some target, returns true if the removal is confirmed
bool confirmRemoval() {
    std::cout << "confirm removal? deleted data cannot be recovered (y/n)" << std::endl;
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
                    throw std::invalid_argument("invalid input: please type a single valid character");
                }
            }
            break;
        } catch (std::invalid_argument &e) {
            std::cout << e.what() << std::endl;
            continue;
        }
    }
}