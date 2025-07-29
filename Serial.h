#ifndef SERIAL
#define SERIAL

#include <vector>
#include <deque>
#include <cstring>
#include <string>
#include <iostream>
#include <iterator>
#include <algorithm>

class Serial {
    //call to serialize a variable
    public:
        template <typename T> static void serialize(T& val, std::deque<uint8_t>& buffer) {
            //calls a different struct based on the type of T
            serializerImpl<T>::push(val, buffer);
        }

        //call to deserialize a variable
        template <typename T> static bool deserialize(T& val, std::deque<uint8_t>& buffer) {
            //calls a different struct based on the type of T
            return serializerImpl<T>::pull(val, buffer);
        }

    private:
        //default implementation of serializerImpl assumes that val is a class/struct with a templated reporter method
        template <typename T> struct serializerImpl {
            //serialize
            static void push(T& val, std::deque<uint8_t>& buffer) {
                serializeReporter r(buffer);
                val.report(r);
            }
            //deserialize
            static bool pull(T& val, std::deque<uint8_t>& buffer) {
                deserializeReporter r(buffer);
                val.report(r);
                return r.ok;
            }
        };

        //templated operator method that will serialize each field that a class/struct reports
        struct serializeReporter {
            std::deque<uint8_t>& buffer;
            serializeReporter(std::deque<uint8_t>& buffer) : buffer(buffer) {}
            template <typename T> void operator()(T& val, uint32_t index) {
                serialize(val, buffer);
            }
        };

        //templated operator method that will deserialize each field that a class/struct reports
        struct deserializeReporter {
            bool ok = true;
            std::deque<uint8_t>& buffer;
            deserializeReporter(std::deque<uint8_t>& buffer) : buffer(buffer) {}
            template <typename T> void operator()(T& val, uint32_t index) {
                if (!deserialize(val, buffer)) ok = false;
            }
        };
        
        //partial specialization that handles vectors
        template <typename T> struct serializerImpl<std::vector<T>> {
            //serialize
            static void push(std::vector<T>& val, std::deque<uint8_t>& buffer) {
                uint32_t size = val.size();
                serialize(size, buffer);
                for (T& dat : val) serialize(dat, buffer);
            }
            //deserialize
            static bool pull(std::vector<T>& val, std::deque<uint8_t>& buffer) {
                uint32_t size;
                if (!deserialize(size, buffer)) return false;
                val.resize(size);
                for (uint32_t i = 0; i < size; ++i) {
                    T dat;
                    if (!deserialize(dat, buffer)) return false;
                    val[i] = dat;
                }
                return true;
            }
        };
};

/* ---------- Specializations ---------- */
//specializations of the serializerImpl struct that handle serialization of primatives
//4 byte int serialization
template <> struct Serial::serializerImpl<int32_t> {
    //serialize
    static void push(int32_t& val, std::deque<uint8_t>& buffer) {
        //first pass, copy data into temporary bytes array
        uint8_t bytes[size];
        memcpy(bytes, &val, size);
        //second pass, add data from bytes to buffer
        buffer.insert(buffer.end(), bytes, bytes + size);
        //third pass for little endian systems, reversing array to make data big endian
        if (!isBigEndian()) std::reverse(buffer.end() - size, buffer.end());        
    }
    //deserialzie
    static bool pull(int32_t& val, std::deque<uint8_t>& buffer) {
        //check that buffer contains enough data to deserialize
        if (buffer.size() < size) return false;
        //optional pass for little endian systems to correct endianness
        if (!isBigEndian()) std::reverse(buffer.begin(), buffer.begin() + size);
        //first pass, move data from buffer to bytes array
        uint8_t bytes[size];
        copy(buffer.begin(), buffer.begin() + size, bytes);
        //second pass, copy from bytes to val
        memcpy(&val, bytes, size);
        //return successful deserialzation
        return true;
    }
    private:
        //size of data type
        static const uint32_t size = 4;
        //checking endianness
        static bool isBigEndian() {
            union {
                uint32_t i;
                char c[4];
            } un = {0x01020304};
            return un.c[0] == 1;
        }
};

//4 byte unsigned int serialization
template <> struct Serial::serializerImpl<uint32_t> {
    //serialize
    static void push(uint32_t& val, std::deque<uint8_t>& buffer) {
        //first pass, copy data into temporary bytes array
        uint8_t bytes[size];
        memcpy(bytes, &val, size);
        //second pass, add data from bytes to buffer
        buffer.insert(buffer.end(), bytes, bytes + size);
        //third pass for little endian systems, reversing array to make data big endian
        if (!isBigEndian()) std::reverse(buffer.end() - size, buffer.end());        
    }
    //deserialzie
    static bool pull(uint32_t& val, std::deque<uint8_t>& buffer) {
        //check that buffer contains enough data to deserialize
        if (buffer.size() < size) return false;
        //optional pass for little endian systems to correct endianness
        if (!isBigEndian()) std::reverse(buffer.begin(), buffer.begin() + size);
        //first pass, move data from buffer to bytes array
        uint8_t bytes[size];
        copy(buffer.begin(), buffer.begin() + size, bytes);
        //second pass, copy from bytes to val
        memcpy(&val, bytes, size);
        //return successful deserialzation
        return true;
    }
    private:
    //size of data type
    static const uint32_t size = 4;
    //checking endianness
    static bool isBigEndian() {
        union {
            uint32_t i;
            char c[4];
        } un = {0x01020304};
        return un.c[0] == 1;
    }
};

//char serialization
template <> struct Serial::serializerImpl<char> {
    //serialize
    static void push(char& val, std::deque<uint8_t>& buffer) {
        //first pass
        uint8_t byte;
        memcpy(&byte, &val, size);
        //second pass
        buffer.push_back(byte);
    }
    //deserialzie
    static bool pull(char& val, std::deque<uint8_t>& buffer) {
        //check that buffer contains enough data to deserialize
        if (buffer.size() == 0) return false;
        //first pass
        uint8_t byte;
        byte = buffer.front();
        //second pass
        memcpy(&val, &byte, size);
        return true;
    }
    private:
        static const uint32_t size = 1;
};

//string serialization
template <> struct Serial::serializerImpl<std::string> {
    //serialize
    static void push(std::string& val, std::deque<uint8_t>& buffer) {
        //simple implemenation is just to copy the string into a char vector then serialize that
        std::vector<char> vect(val.begin(), val.end());
        serialize(vect, buffer);
    }
    //deserialzie
    static bool pull(std::string& val, std::deque<uint8_t>& buffer) {
        std::vector<char> vect;
        if (!deserialize(vect, buffer)) return false;
        val = std::string(vect.begin(), vect.end());
        return true;
    }
};
#endif