#ifndef SERIAL
#define SERIAL

#include <vector>
#include <queue>
#include <cstring>
#include <string>
#include <iostream>

class Serial {
    //call to serialize a variable
    public:
        template <typename T> static void serialize(const T& val, std::queue<uint8_t>& buffer) {
            //calls a different struct based on the type of T
            serializerImpl<T>::push(val, buffer);
        }

        //call to deserialize a variable
        template <typename T> static bool deserialize(T& val, std::queue<uint8_t>& buffer) {
            //calls a different struct based on the type of T
            return serializerImpl<T>::pull(val, buffer);
        }

    private:
        //default implementation of serializerImpl assumes that val is a class/struct with a templated reporter method
        template <typename T> struct serializerImpl {
            //serialize
            static void push(const T& val, std::queue<uint8_t>& buffer) {
                serializeReporter r(buffer);
                val.report(r);
            }
            //deserialize
            static bool pull(T& val, std::queue<uint8_t>& buffer) {
                deserializeReporter r(buffer);
                val.report(r);
                return r.ok;
            }
        };

        //templated operator method that will serialize each field that a class/struct reports
        struct serializeReporter {
            std::queue<uint8_t>& buffer;
            serializeReporter(std::queue<uint8_t>& buffer) : buffer(buffer) {}
            template <typename T> void operator()(const T& val) {
                serialize(val, buffer);
            }
        };

        //templated operator method that will deserialize each field that a class/struct reports
        struct deserializeReporter {
            bool ok = true;
            std::queue<uint8_t>& buffer;
            deserializeReporter(std::queue<uint8_t>& buffer) : buffer(buffer) {}
            template <typename T> void operator()(T& val) {
                if (!deserialize(val, buffer)) ok = false;
            }
        };
        
        
        //partial specialization that handles vectors
        template <typename T> struct serializerImpl<std::vector<T>> {
            //serialize
            static void push(const std::vector<T>& val, std::queue<uint8_t>& buffer) {
                uint32_t size = val.size();
                serialize(size, buffer);
                for (const T& dat : val) serialize(dat, buffer);
            }
            //deserialize
            static bool pull(std::vector<T>& val, std::queue<uint8_t>& buffer) {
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
    static void push(const int32_t& val, std::queue<uint8_t>& buffer) {
        uint8_t bytes[4];
        std::memcpy(bytes, &val, 4);
        if (isBigEndian()) {
            for (int i = 0; i < 4; ++i) {
                buffer.push(bytes[i]);
            }
        } else {
            for (int i = 3; i >= 0; --i) {
                buffer.push(bytes[i]);
            }
        }
    }
    //deserialzie
    static bool pull(int32_t& val, std::queue<uint8_t>& buffer) {
        if (buffer.size() == 0) return false;
        uint8_t bytes[4];
        if (isBigEndian()) {
            for (int i = 0; i < 4; ++i) {
                bytes[i] = buffer.front();
                buffer.pop();
            }
        } else {
            for (int i = 3; i >= 0; --i) {
                bytes[i] = buffer.front();
                buffer.pop();
            }
        }
        std::memcpy(&val, bytes, 4);
        return true;
    }
    private:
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
    static void push(const uint32_t& val, std::queue<uint8_t>& buffer) {
        uint8_t bytes[4];
        std::memcpy(bytes, &val, 4);
        if (isBigEndian()) {
            for (int i = 0; i < 4; ++i) {
                buffer.push(bytes[i]);
            }
        } else {
            for (int i = 3; i >= 0; --i) {
                buffer.push(bytes[i]);
            }
        }
    }
    //deserialzie
    static bool pull(uint32_t& val, std::queue<uint8_t>& buffer) {
        if (buffer.size() == 0) return false;
        uint8_t bytes[4];
        if (isBigEndian()) {
            for (int i = 0; i < 4; ++i) {
                bytes[i] = buffer.front();
                buffer.pop();
            }
        } else {
            for (int i = 3; i >= 0; --i) {
                bytes[i] = buffer.front();
                buffer.pop();
            }
        }
        std::memcpy(&val, bytes, 4);
        return true;
    }
    private:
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
    static void push(const char& val, std::queue<uint8_t>& buffer) {
        uint8_t byte;
        std::memcpy(&byte, &val, 1);
        buffer.push(byte);
    }
    //deserialzie
    static bool pull(char& val, std::queue<uint8_t>& buffer) {
        if (buffer.size() == 0) return false;
        uint8_t byte = buffer.front();
        buffer.pop();
        std::memcpy(&val, &byte, 1);
        return true;
    }
};

//string serialization
template <> struct Serial::serializerImpl<std::string> {
    //serialize
    static void push(const std::string& val, std::queue<uint8_t>& buffer) {
        std::vector<char> vect(val.begin(), val.end());
        serialize(vect, buffer);
    }
    //deserialzie
    static bool pull(std::string& val, std::queue<uint8_t>& buffer) {
        if (buffer.size() == 0) return false;
        std::vector<char> vect;
        deserialize(vect, buffer);
        std::string result = "";
        for (char c : vect) {
            result += c;
        }
        val = result;
        return true;
    }
};
#endif