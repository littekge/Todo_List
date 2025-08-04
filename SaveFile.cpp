#include "SaveFile.h"

//SaveFile constructor, reads from file and loads contents into char vector
SaveFile::SaveFile(std::string d) {
    directory = d;
    name = "";
    buffer = {};
    isOpen = false;
}

//loads data from a file
void SaveFile::load(std::string fileName) {
    if (!isOpen) {
        name = fileName;
        std::ifstream in;
        //attempting to open file
        in.open(directory + name, std::ios::binary);
        if (!in.is_open()) throw std::runtime_error("file is either inaccessible or doesn't exist in directory");
        //getting file size
        in.seekg(0, std::ios::end);
        std::streamsize fileSize = in.tellg();
        in.seekg(0, std::ios::beg);
        //ensuring file can be read
        if (fileSize > 0) {
            //reading contents of file
            std::vector<char> tempbuf(fileSize);
            in.read(tempbuf.data(), fileSize);
            //clearing buffer in case other file was previously open
            buffer.clear();
            //reading to buffer
            for (int i = 0; i < fileSize; i++) {
                buffer.push_back(static_cast<uint8_t>(tempbuf[i]));
            }
        } else {
            in.close();
            throw std::runtime_error("file does not contain any data");
        }
        isOpen = true;
        in.close();
    } else {
        throw std::runtime_error("file is already loaded");
    }
}

//saves data from the buffer to the current file
void SaveFile::save() {
    if (isOpen) {
        //opening/creating file
        std::ofstream out;
        out.open(directory + name, std::ios::binary);
        //copying buffer to temp buffer
        std::streamsize fileSize = buffer.size();
        std::vector<char> tempbuf(fileSize);
        for (std::streamsize i = 0; i < fileSize; i++) {
            tempbuf[i] = static_cast<char>(buffer[i]);
        }
        //writing data
        out.write(tempbuf.data(), fileSize);
        out.close();
    } else {
        throw std::runtime_error("no file has been opened");
    }
}

//saves data from the buffer to a different file
void SaveFile::saveAs(std::string fileName) {
    if (isOpen) {
        make(fileName);
        std::string temp = name;
        name = fileName;
        save();
        name = temp;
    } else {
        throw std::runtime_error("no file has been opened");
    }
}

//creates a new file
void SaveFile::make(std::string fileName) {
    //checking if file already exists
    std::ifstream check;
    check.open(directory + fileName, std::ios::binary);
    if (check.is_open()) throw std::runtime_error("file already exists");
    check.close();
    //creating the file
    std::ofstream make;
    make.open(directory + fileName, std::ios::binary);
    make.close();
}

//creates a backup of the current file
void SaveFile::backup() {
    saveAs(name + ".bak");
}

//restores the current file from its backup
void SaveFile::restore() {
    SaveFile backup(directory);
    try {
        backup.load(name + ".bak");
    } catch (const std::runtime_error& e) {
        throw std::runtime_error("backup does not exist in directory");
    }
    backup.saveAs(name);
}

//"closes" a file
void SaveFile::close() {
    name = "";
    isOpen = false;
    buffer.clear();
}

void SaveFile::printBuffer() {
    for (uint8_t d : buffer) {
        std::cout << (int)(d) << std::endl;
    }
}