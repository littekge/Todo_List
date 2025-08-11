#include "SaveFile.h"
#include "List.h"
#include "Task.h"
#include "machine.h"
#include <map>
#include <functional>

/*
interpreter wants to:
1. split input into parsable args [DONE]
2. check and reference command
3. loop through the commands arguments and match valid arguments with data
    - return an error if there is an invalid argument
    - run the command if arguments are valid
*/




    
struct command {
    std::string name;
    std::function<void(void)> run;
};

/* 
run "test me" -f
# read run
pos = "
# check for closing "
read "test me" 

cases for "":
1. no closing "
    - parse with spaces like normal
2. closing " with space but not end of string
    - read content in quotes, continue parsing like normal afterwards
3. closing " with no space but not end of string
    - parse with spaces like normal
4. closing " with no space at end of string
    - read content in quotes and return
5. closing " with space at end of string
    - read content in quotes and return
*/


//function to get a command from cin
std::vector<std::string> getCommand() {
    //variables
    std::vector<std::string> result;
    bool quoted = false;
    std::string word = "";
    //recursive lambda
    auto get = [&](auto&& get) -> void {
        //getting the users input
        std::string line;
        getline(std::cin, line);
        //iterating over each character
        for (size_t i = 0; i < line.size(); i++) {
            //if unquoted and a space is found, add next word to final result
            if ((line[i] == ' ') && !quoted) {
                result.push_back(word);
                word = "";
            //else if a quote is detected set/unset the quoted flag
            } else if (line[i] == '\"') {
                quoted = !quoted;
            //otherwise a regular character is detected and is added to the current word
            } else {
                word.push_back(line[i]);
            }
        }
        //if the quoted flag is true, more input is needed until an end quote is reached
        if (quoted) {
            //each "enter" by the user is interpreted as a space
            word.push_back(' ');
            //prompt user for additional input
            std::cout << ">> ";
            //call functinon recursively on next user input
            get(get);
        } else {
            //if quoted flag is false add the last word and return
            result.push_back(word);
        }
    };
    get(get);
    return result;
}
/*
//splits a string by whitespace
std::vector<std::string> split(const std::string& input) {
    std::vector<std::string> temp, result;
    size_t pos = 0, found;
    //split by space
    while ((found = input.find(' ', pos)) != std::string::npos) {
            temp.push_back(input.substr(pos, found - pos));
            pos = found + 1;
    }
    // Add the last word
    if (pos < input.size()) {
        temp.push_back(input.substr(pos));
    }
    //checking for quoted words and constructing the final result
    for (int i = 0; i < temp.size(); i++) {
        if (*temp[i].begin() == '\"') {
            std::string quoted = temp[i];
            quoted.erase(quoted.begin());
            for (int j = i + 1; j < temp.size(); j++) {
                quoted += " " + temp[j];
                if (*(temp[j].end() - 1) == '\"') {
                    quoted.erase(quoted.end() - 1);
                }
            }
        } else {
            result.push_back(temp[i]);
        }
    }
    return result;
}
//adsfs
*/
int main() {
    std::unordered_map<std::string, command> commands;
    commands["help"] = {"help", []() {std::cout << "help called" << std::endl;}};

    sysClear();
    std::cout << rang::fgB::blue << rang::style::bold << "Gabe's Todo List v0.5" << rang::fg::reset << rang::style::reset << std::endl;
    std::cout << "enter a command or type \"help\"" << std::endl;
    while (true) {
        std::cout << "$ ";
        std::vector<std::string> inputs = getCommand();
        for (std::string s : inputs) {
            std::cout << s << "76" << std::endl;
        }
        if (commands.count(inputs[0]) == 1) {
            commands.at(inputs[0]).run();
        }
    }
}



/*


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

*/