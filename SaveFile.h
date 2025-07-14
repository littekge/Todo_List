/* Gabe Litteken
 * 6/16/2025
 * 
 * wrapper class that can serialize all non-pointer data types. 
 * 
 */

#ifndef SERIAL_WRAPPER
#define SERIAL_WRAPPER

#include <fstream>
#include <iostream>
#include <queue>
#include "Serial.h"

class SaveFile : Serial {
    private:
        //name of the file being used
        std::string fileName;
        //buffer that the SaveFile reads from and writes to
        std::queue<uint8_t> buffer;
    public:
        //constructor and destructor
        SaveFile(std::string fileName);
        ~SaveFile();

        //only public member functions of the SaveFile, everything else should be handled internally within the class
        template <typename T> void write(const T& val) {
            Serial::serialize<T>(val, buffer);
        }
        template <typename T> bool read(T& val) {
            return Serial::deserialize<T>(val, buffer);
        }
};

//SaveFile constructor, reads from file and loads contents into char vector
SaveFile::SaveFile(std::string name) {
    fileName = name;
    std::ifstream in;
    in.open(fileName, std::ios::binary);
    if (in.fail()) return;
    in.seekg(0, in.end);
    uint32_t length = in.tellg();
    in.seekg(0, in.beg);
    char* inBuffer = new char[length];
    in.read(inBuffer, length);
    for (uint32_t i = 0; i < length; i++) {
        buffer.push(static_cast<uint8_t>(inBuffer[i]));
    }
    in.close();
    delete[] inBuffer;
}

SaveFile::~SaveFile() {
    std::ofstream out;
    out.open(fileName, std::ios::binary);
    uint32_t length = buffer.size();
    char* outBuffer = new char[length];
    for (uint32_t i = 0; i < length; i++) {
        outBuffer[i] = static_cast<char>(buffer.front());
        buffer.pop();
    }
    out.write(outBuffer, length);
    out.close();
    delete[] outBuffer;
}

#endif
