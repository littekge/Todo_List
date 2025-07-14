#include "machine.h"

//clears the screen 
void sysClear() {
    system("clear");
}


void getPath(std::string& directory) {
    directory.erase(directory.find_last_of('/')+1);
}