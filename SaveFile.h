/*
SaveFile class
serves as a wrapper for the serial class that facilitates file operations (reads and writes) using a deque buffer.

basic functions:
- ability to create and manage a filesystem.
- ability to load, save, and create files.
- ability to create backups and restore missing data.
*/

#ifndef SERIAL_WRAPPER
#define SERIAL_WRAPPER

#include <fstream>
#include <iostream>
#include <deque>
#include "Serial.h"

class SaveFile : Serial {
    private:
        //directory in which the files should be stored
        std::string directory;
        //name of the file being accessed
        std::string name;
        //status of file
        bool isOpen;
        //buffer that the SaveFile reads from and writes to
        std::deque<uint8_t> buffer;
    public:
        //constructor and destructor
        SaveFile(std::string d);

        //file manipulations
        void load(std::string fileName);
        void save();
        void saveAs(std::string fileName);
        void make(std::string filename);
        void backup();
        void restore();
        void close();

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
