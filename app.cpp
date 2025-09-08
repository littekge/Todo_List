#include "List.h"
#include "Task.h"
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include "ftxui/component/captured_mouse.hpp"  // for ftxui
#include "ftxui/component/component.hpp"  // for Button, Horizontal, Renderer
#include "ftxui/component/component_base.hpp"      // for ComponentBase
#include "ftxui/component/screen_interactive.hpp"  // for ScreenInteractive
#include "ftxui/dom/elements.hpp"  // for separator, gauge, text, Element, operator|, vbox, border
 
/*
interpreter wants to:
1. split input into parsable args [DONE]
2. check and reference command
3. loop through the commands arguments and match valid arguments with data
    - return an error if there is an invalid argument
    - run the command if arguments are valid
*/

void buildScreen() {
    using namespace ftxui;


    //dropdown
    std::vector<std::string> entries = {"test", "test2"};
    int selected = 0;
    auto dd = Dropdown(&entries, &selected) | flex;

    auto dropdown_renderer = Renderer(dd, [&] {
        switch (selected) {
            case 0: {
                
                break;
            }
            case 1: {
                break;
            }
            default: {
                break;
            }
        }
    });
    
    //top level components
    auto components = Container::Vertical({dd});
    

    auto renderer = Renderer(components, [&] {
        return hbox({
            vbox({
                text("display")
            }) | flex,
            vbox({
                vbox({
                    text("options"),
                    dd->Render()
                }) | border | flex,
                hbox({
                    text("stuff")
                }) | border | flex
            }) | flex
        }) | border | flex;
    });
    
    auto screen = ScreenInteractive::Fullscreen();
    screen.Loop(renderer);
}

int main() {
    buildScreen();
}

/*
//base argument
struct iArgument {
    bool enable;
    virtual void reset();
};

//argument with data
template <typename T> struct Argument : public iArgument {
    T data;
    void reset() override {
        data = T();
        enable = false;
    };
};

//base command class
class iCommand {
    protected:
        //name, description, and function that serves as the actual exectution of the command
        std::string name;
        std::string description;
        std::function<void(void)> funct;
    public:
        //wrapper function that runs the command
        virtual void run(std::vector<std::string> inputArgs) = 0;
        //function that resets the command to it's base state (resetting args to base)
        virtual void reset() = 0;
        //function that returns a standardized description of the command
        virtual std::string what() = 0;
};

//command class with arguments
class ArgCommand : public iCommand {
    protected:
        std::vector<std::unique_ptr<iArgument>> args;
    public:
        //constructor
        ArgCommand(std::string n, std::string d, std::function<void(void)> f, std::vector<std::unique_ptr<iArgument>> a) {
            name = n;
            description = d;
            funct = f;
            args = a;
        };
        
        void run(std::vector<std::string> inputArgs) override {
            size_t found;
            std::string data;
            for (std::string s : inputArgs) {
                if ((found = s.find("=")) != std::string::npos) {
                    data = s.substr(found, std::string::npos);
                } else {
                    data = "";
                }
            }
            funct();
            reset();
        };

        void reset() override {
            for (auto& a : args) {
                a->reset();
            }
        };

        std::string what() override {
            return "temp";
        };
};

//function to get a command from cin
std::vector<std::string> getCommand() {
    //variables
    std::vector<std::string> result;
    bool quoted = false;
    std::string word;
    std::string line;
    //getting the users input
    while (getline(std::cin, line)) {
        //iterating over each character
        for (size_t i = 0; i < line.size(); i++) {
            //if unquoted and a space is found, add next word to final result
            if ((line[i] == ' ' || line[i] == '\t') && !quoted) {
                //check if word has characters before adding
                if (!word.empty()) {
                    result.push_back(word);
                    word.clear();
                }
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
        //if quoted flag is false add the last word and break
        } else {
            if (!word.empty()) {
                result.push_back(word);
                word.clear();
            }
            break;
        }
    }
    return result;
}

int main() {
    std::unordered_map<std::string, iCommand> commands;
    //commands["help"] = {"help", "desc", []() {std::cout << "help called" << std::endl;}};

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