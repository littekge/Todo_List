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
#include <deque>
#include "Serial.h"

class SaveFile : Serial {
    private:
        //name of the file being used
        std::string fileName;
        //buffer that the SaveFile reads from and writes to
        std::deque<uint8_t> buffer;
    public:
        //constructor and destructor
        SaveFile(std::string fileName);
        ~SaveFile();

        //only public member functions of the SaveFile, everything else should be handled internally within the class
        template <typename T> void write(T& val) {
            Serial::serialize<T>(val, buffer);
        }
        template <typename T> bool read(T& val) {
            return Serial::deserialize<T>(val, buffer);
        }
};

#endif
