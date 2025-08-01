/*
SaveFile class
serves as a wrapper for the serial class that facilitates file operations (reads and writes) using a deque buffer.

basic functions:
- ability to create and manage a filesystem.
- ability to load, save, and create files.
- ability to create backups and restore missing data.

filesystem should work as follows:
- ./dat/ contains save files for the program
- ./bak/ contains backups
*/

#ifndef SERIAL_WRAPPER
#define SERIAL_WRAPPER

#include <fstream>
#include <iostream>
#include <deque>
#include "Serial.h"

class SaveFile : Serial {
    private:
        //name of the file being used
        std::string fileName;
        //buffer that the SaveFile reads from and writes to
        std::deque<uint8_t> buffer;
        //streams to write and read from
        std::ifstream in;
    public:
        //constructor and destructor
        SaveFile();
        ~SaveFile();
        
        //file manipulations
        void load(std::string fileName);
        void save();
        void saveAs(std::string fileName);
        void make(std::string filename);
        void backup();
        void restore();

        //print buffer
        void printBuffer();

        //reading and writing methods
        template <typename T> void write(T& val) {
            Serial::serialize<T>(val, buffer);
        }
        template <typename T> bool read(T& val) {
            return Serial::deserialize<T>(val, buffer);
        }
};

#endif
