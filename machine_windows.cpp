#include "machine.h"

//clears the screen 
void sysClear() {
    system("cls");
}


std::string getPath(std::string directory) {
    directory.erase(directory.find_last_of('\\')+1);
    return directory;
}
