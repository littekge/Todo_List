
#include <ftxui/screen/screen.hpp>
#include <ftxui/screen/color.hpp>
#include "ftxui/component/captured_mouse.hpp"  // for ftxui
#include "ftxui/component/component.hpp"  // for Button, Horizontal, Renderer
#include "ftxui/component/component_base.hpp"      // for ComponentBase
#include "ftxui/component/screen_interactive.hpp"  // for ScreenInteractive
#include "ftxui/dom/elements.hpp"  // for separator, gauge, text, Element, operator|, vbox, border
#include "command.h"

//parses input from the command line
struct InputParser {
    private:
        bool success = false;
    public:
        bool isSuccessful() {
            return success;
        }

        std::vector<std::string> parseInput(std::string line) {
            //variables
            std::vector<std::string> result;
            bool quoted = false;
            std::string word;
            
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
            //if the quoted flag is true, more input is needed until an end quote is reached, success = false
            if (quoted) {
                success = false;
                return {};
            //if quoted flag is false add the last word and break
            } else {
                if (!word.empty()) {
                    result.push_back(word);
                    word.clear();
                }
                success = true;
            }
            return result;
        }
};

int main() {

    //defining screen 
    auto screen = ftxui::ScreenInteractive::Fullscreen();
   
    /* ---------- Outermost Vertical Layout ---------- */
    //vector containing components in outermost layout
    std::vector<ftxui::Component> baseLayout_c;

        /* ---------- Horizontal Display Layout ---------- */
        //vector containing components in inner display layout
        std::vector<ftxui::Component> dispLayout_c;

            //adding initial display text
            auto initialText = ftxui::Renderer([] {return ftxui::text("Welcome to your TODO list");}) | ftxui::flex;
            dispLayout_c.push_back(initialText);

        //adding children to horizontal display container
        auto dispLayout = ftxui::Container::Horizontal(dispLayout_c);
        /* Rendering each component in dispLayout individually to allow for addition of 
           components during runtime */
        auto dispRenderer = ftxui::Renderer(dispLayout, [&dispLayout_c] {
            ftxui::Elements elements;
            for (const auto& child : dispLayout_c) {
                elements.push_back(child->Render());
            }
            return hbox(elements);
        }) | ftxui::border | ftxui::flex;
        //add final display renderer to the children vector for the outer layout
        baseLayout_c.push_back(dispRenderer);
        /* ---------- End ---------- */

        
        /* ---------- Horizontal Status Layout ---------- */
        //vector containing components in error layout
        std::vector<ftxui::Component> statusLayout_c;

            //adding error text
            ftxui::Color statusText_color = ftxui::Color::White;
            std::string statusText_t = "test text";
            auto statusText = ftxui::Renderer([&statusText_t, &statusText_color] {return ftxui::paragraph(statusText_t) | color(statusText_color);}) | ftxui::border | ftxui::flex;
            statusLayout_c.push_back(statusText);

            //adding the creature
            std::string monkey_t = 
R"(           __,__
  .--.  .-"     "-.  .--.
 / .. \/  .-. .-.  \/ .. \
| |  '|  /   Y   \  |'  | |
| \   \  \ 0 | 0 /  /   / |
 \ '- ,\.-"`` ``"-./, -' /
  `'-' /_   ^ ^   _\ '-'`
      |  \._   _./  |
      \   \ `~` /   /
       '._ '-=-' _.'
          '~---~'          )";
            auto monkey = ftxui::Renderer([&monkey_t] {return ftxui::paragraph(monkey_t);}) | ftxui::border;
            statusLayout_c.push_back(monkey);
        
        //adding children to error containerborder |
        auto statusLayout = ftxui::Container::Horizontal(statusLayout_c);
        /* Rendering each component in errorLayout individually to allow for addition of 
        components during runtime */
        auto statusRenderer = ftxui::Renderer(statusLayout, [&statusLayout_c] {
            ftxui::Elements elements;
            for (const auto& child : statusLayout_c) {
                elements.push_back(child->Render());
            }
            return ftxui::hbox(elements);
        });
        //add completed renderer to dispLayout children
        baseLayout_c.push_back(statusRenderer);
        /* ---------- End ---------- */

        //defining input command component
        std::string command;
        ftxui::Component inputCommand = ftxui::Input(&command, "Enter Command") | ftxui::border;
        //add input box to outermost layout
        baseLayout_c.push_back(inputCommand);

    //adding children to outermost container
    auto baseLayout = ftxui::Container::Vertical(baseLayout_c);
    /* Rendering each component in baseLayout individually to allow for addition of 
       components during runtime */
    auto baseRenderer = ftxui::Renderer(baseLayout, [&baseLayout_c] {
        ftxui::Elements elements;
        for (const auto& child : baseLayout_c) {
            elements.push_back(child->Render());
        }
        return vbox(elements);
    });
    /* ---------- End ---------- */


    //commands
    std::unordered_map<std::string, std::unique_ptr<iCommand>> commands;
    commands["help"] = std::make_unique<Command>(
        "help", 
        "desc", 
        [&]() {
            std::string testtext;
            testtext = "help called\n";
            if (commands["help"]->args["-t"]->enable) {
                testtext += "with arg\n";
            }
            if (commands["help"]->args["-f"]->enable) {
                testtext += "with -f = " + commands["help"]->args["-f"]->data + "\n";
            }
            auto rend = ftxui::Renderer([testtext] {return ftxui::paragraph(testtext);});
            dispLayout_c[0] = rend;
        },
        {
            {"-t", std::make_unique<Argument>(
                "-t",
                false
            )},
            {"-f", std::make_unique<Argument>(
                "-f",
                true
            )}
        }
    );

    //adding event handling to base Renderer
    baseRenderer |= ftxui::CatchEvent([&](ftxui::Event event) {
        try {
            //catches when enter is pressed
            if (event == ftxui::Event::Character("\n")) {
                InputParser in;
                std::vector<std::string> parsedCommand;
                //attempts to parse command
                if (command != "") {
                    parsedCommand = in.parseInput(command);
                } else {
                    return true;
                }
                //if parse is success run the command
                if (in.isSuccessful()) {
                    command.clear();
                    std::string keyword = parsedCommand[0];
                    std::vector<std::string> args(parsedCommand.begin() + 1, parsedCommand.end());
                    if (commands.count(keyword) == 1) {
                        commands.at(keyword)->run(args);
                        statusText_color = ftxui::Color::White;
                        statusText_t = "Success!";
                        return true;
                    } else {
                        throw std::runtime_error("Error: no such command \"" + keyword + "\" exists\nType \"help\" for a list of valid commands");
                    }
                }
                //otherwise return false
                return false;
            }
            return false;
        } catch (const std::exception &e) {
            statusText_color = ftxui::Color::Red;
            statusText_t = e.what();
            return true;
        }
    });

    //run screen
    screen.Loop(baseRenderer);
}

/*
//base argument
class Argument {
    private:
        bool needsData_;
    public:
        std::string name;
        bool enable;
        std::string data;

        Argument() = default;

        Argument(std::string n, bool nd) {
            name = n;
            needsData_ = nd;
            enable = false;
            data = "";
        }

        bool needsData() { 
            return needsData_; 
        }
        
        void reset() {
            enable = false;
            data = "";
        }
};

//command class with arguments
class Command {
    public:
        std::string name;
        std::string description;
        std::function<void(void)> funct; 
        std::unordered_map<std::string, Argument> args;

        Command() = default;
        
        //constructor
        Command(std::string n, std::string d, std::function<void(void)> f, std::unordered_map<std::string, Argument> a) {
            name = n;
            description = d;
            funct = f;
            args = a;
        }
        
        void run(std::vector<std::string> inputArgs) {
            for (auto it = inputArgs.begin(); it != inputArgs.end();  ++it) {
                if (args.count(*it) == 1) {
                    args[*it].enable = true;
                    if (args[*it].needsData() && (it + 1) != inputArgs.end()) {
                        args[*it].data = *(it+1);
                        it++;
                    }
                }
            }
            funct();
            reset();
        }

        void reset() {
            for (auto& a : args) {
                a.second.reset();
            }
        }

        std::string what() {
            return "usage:\n" + name + "\n" + description + "";
        }
};

*/





/*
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
*/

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