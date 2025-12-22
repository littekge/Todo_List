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
        throw std::invalid_argument("Error: incomplete input; ensure that all quotes are closed");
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

void CLI::Interface::add(iCommand& com) {
    
}