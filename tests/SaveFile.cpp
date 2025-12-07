#include "SaveFile.h"

//SaveFile constructor, reads from file and loads contents into char vector
SaveFile::SaveFile() {
    fileName = "";
}

SaveFile::~SaveFile() {
    
}

void SaveFile::printBuffer() {
    for (uint8_t d : buffer) {
        std::cout << (int)(d) << std::endl;
    }
}