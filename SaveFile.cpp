#include "SaveFile.h"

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
        buffer.push_back(static_cast<uint8_t>(inBuffer[i]));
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
        buffer.pop_front();
    }
    out.write(outBuffer, length);
    out.close();
    delete[] outBuffer;
}

void SaveFile::printBuf() {
    for (uint8_t d : buffer) {
        std::cout << (int)(d) << std::endl;
    }
}