#include "Interface.h"

//parses input from the command line
std::vector<std::string> CLI::Interface::parse(std::string line) {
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
    //if the quoted flag is true once the input is complete, the command input is invalid and throws an error.
    if (quoted) {
        throw std::runtime_error("Error: incomplete input; ensure that all quotes are closed");
        return {};
    //if quoted flag is false add the last word and return
    } else {
        if (!word.empty()) {
            result.push_back(word);
            word.clear();
        }
    }
    return result;
}

//attempts to execute a command
void CLI::Interface::execute(std::string input) {
    std::vector<std::string> parsedCommand = parse(input);
    std::string keyword = parsedCommand[0];
    std::vector<std::string> inputArgs(parsedCommand.begin() + 1, parsedCommand.end());
    if (commands.count(keyword) == 1) {
        //run command
        Context ctx;
        for (auto it = inputArgs.begin(); it != inputArgs.end(); ++it) {
            
        }
    } else {
        //throw error
        throw std::runtime_error("Error: no such command \"" + keyword + "\" exists\nType \"help\" for a list of valid commands");
    }

}