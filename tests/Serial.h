/*
file that contains serialization and deserialization methods.

Overall class requirements:
    -must not use a constructor or destructor for the overall class (class only exists for method
    visability and organization)
    -the only public methods should be the static top level serialize and deserialize methods, 
    everything else should be hidden internally.
    -all functions used in the specializations of serializerImpl must be contained within that specialization.
    -all serialized data with a variable size must have a uint32_t size prefix.

general process:
    1. (de)serialize method template is called
    2. correct serializerImpl is called
    3. push/pull (serializing/deserializing) method is called in serializerImpl
    4. push/pull method either serializes/deserializes a value or calls serialize/deserialize method template
    5. process occurs recursively until full serialization/deserialization is complete

for primatives:
    -serialization and deserialization will be double pass.
    -bits must be perfectly transfered from variables to buffer and vice versa (memcpy takes care of this).
    -implementation must be fully portable between different operating systems.
    -all reordering of data must occur within the buffer itself, not the variables passed to the serializer.
    
    write rules:
        -a given primative must be written in a single memory operation.
        -the variable to be written must not be modified during the write operation (memcpy takes care of this).
    read rules:
        -a primative must be read in a single memory operation.
        -any potential failure to read must be a conditional that returns false if there is a read error.

for user-implemented classes:
    -each field must have an associated id reported with it
    -field ids start at 1
    -ids must be in ascending order
    -old ids cannot be reused if a field is deleted
    
    serialization:
        1. serialize field id
            [id]
        2. serialize field data
            [id][data]
        3. serialize size of field
            [id][data][size]
        4. rotate sub array
            [id][size][data]
        5. repeat for every field
            [id][size][data][id][size][data][id][size][data]
        6. serialize size of entire class
            [id][size][data][id][size][data][id][size][data][class size]
        7. rotate such that size of class is first
            [class size][id][size][data][id][size][data][id][size][data]

    deserialization:
        1. deserialize class size
        2. pull class from main array into secondary buffer
        3. deserialize first id
        4. use iterator to search for field within secondary buffer
            -deserialize if field is found, set to default if field is not found
        5. repeat for all fields
        6. return true
        

        
*/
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
            //initial cursor position
            size_t pos = 0;
            //calls a different struct based on the type of T
            if (serializerImpl<T>::pull(val, buffer, pos)) {
                //erase buffer on success
                buffer.erase(buffer.begin(), buffer.begin() + pos);
                return true;
            } else {
                return false;
            }
        }

        

    private:
        //deserialization overload to maintain position
        template <typename T> static bool deserialize(T& val, std::deque<uint8_t>& buffer, size_t& pos) {
            //calls a different struct based on the type of T
            return serializerImpl<T>::pull(val, buffer, pos);
        }

        //check endianness
        static bool isBigEndian() {
            union {
                uint32_t i;
                char c[4];
            } un = {0x01020304};
            return un.c[0] == 1;
        }

        //default implementation of serializerImpl assumes that val is a class/struct with a templated reporter method
        template <typename T> struct serializerImpl {
            //serialize
            static void push(T& val, std::deque<uint8_t>& buffer) {
                //save current size of buffer
                uint32_t sizeBefore = buffer.size();
                //serialize object
                serializeReporter r(buffer);
                val.report(r);
                //save new size of buffer after object is serialized
                uint32_t sizeAfter = buffer.size();
                //serialize size of object
                uint32_t size = sizeAfter - sizeBefore;
                serialize(size, buffer);
                //rotate until size of object comes before object data
                std::rotate(buffer.begin() + sizeBefore, buffer.begin() + sizeAfter, buffer.end());
            }
            //deserialize
            static bool pull(T& val, std::deque<uint8_t>& buffer, size_t& pos) {
                //deserializing size
                uint32_t size;
                if (!deserialize(size, buffer, pos)) return false;
                //moving data from main buffer to sub-buffer
                std::deque<uint8_t> subbuffer(buffer.begin() + pos, buffer.begin() + pos + size);
                //new cursor for subbuffer
                size_t subpos = 0;
                //deserializing
                deserializeReporter r(subbuffer, subpos);
                val.report(r);
                //advancing cursor
                pos += size;
                //returning ok
                return r.ok;
            }
        };

        //templated operator method that will serialize each field that a class/struct reports
        struct serializeReporter {
            std::deque<uint8_t>& buffer;
            serializeReporter(std::deque<uint8_t>& buffer) : buffer(buffer) {}
            //serialization just serializes all reported fields with index and then data
            template <typename T> void operator()(T& val, uint32_t ID) {
                //serialize index
                serialize(ID, buffer);
                //save current size of buffer
                uint32_t sizeBefore = buffer.size();
                //serialize object
                serialize(val, buffer);
                //save new size of buffer after object is serialized
                uint32_t sizeAfter = buffer.size();
                //serialize size of object
                uint32_t size = sizeAfter - sizeBefore;
                serialize(size, buffer);
                //rotate until size of object comes before object data
                std::rotate(buffer.begin() + sizeBefore, buffer.begin() + sizeAfter, buffer.end());
            }
        };

        //templated operator method that will deserialize each field that a class/struct reports
        struct deserializeReporter {
            bool ok = true;
            std::deque<uint8_t>& buffer;
            size_t& pos;
            deserializeReporter(std::deque<uint8_t>& buffer, size_t& pos) : buffer(buffer), pos(pos) {}
            template <typename T> void operator()(T& val, uint32_t rID) {
                while(true) {
                    //check if buffer has more data
                    if (pos >= buffer.size() - 1) {
                        //field was not found, set to default value and return
                        val = T();
                        //reset cursor
                        pos = 0;
                        //return success
                        ok = true;
                        return;
                    }
                    //check next id and size
                    uint32_t dID;
                    uint32_t size;
                    if (!deserialize(dID, buffer, pos)) {ok = false; return;}
                    if (!deserialize(size, buffer, pos)) {ok = false; return;}
                    //compare dID to rID
                    if (dID == rID) {
                        //deserialize field if found
                        if (!deserialize(val, buffer, pos)) {ok = false; return;}
                        //reset cursor position to prep for next reported field
                        pos = 0;
                        //return on success
                        ok = true;
                        return;
                    } else {
                        //else check next field
                        pos += size;
                    } 
                }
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
            static bool pull(std::vector<T>& val, std::deque<uint8_t>& buffer, size_t& pos) {
                uint32_t size;
                if (!deserialize(size, buffer, pos)) return false;
                val.resize(size);
                for (uint32_t i = 0; i < size; ++i) {
                    T dat;
                    if (!deserialize(dat, buffer, pos)) return false;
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
        std::memcpy(bytes, &val, size);
        // reversing array to make data big endian if needed
        if (!isBigEndian()) std::reverse(bytes, bytes + size);
        //second pass, add data from bytes to buffer
        buffer.insert(buffer.end(), bytes, bytes + size);
        
    }
    //deserialize
    static bool pull(int32_t& val, std::deque<uint8_t>& buffer, size_t& pos) {
        //check that buffer contains enough data to deserialize
        if (pos + size > buffer.size()) return false;
        //first pass, move data from buffer to bytes array
        uint8_t bytes[size];
        std::copy(buffer.begin() + pos, buffer.begin() + pos + size, bytes);
        // reversing array to make data big endian if needed
        if (!isBigEndian()) std::reverse(bytes, bytes + size);
        //second pass, copy from bytes to val
        std::memcpy(&val, bytes, size);
        //advancing cursor
        pos += size;
        //return successful deserialzation
        return true;
    }
    private:
        //size of data type
        static const uint32_t size = 4;
};

//4 byte unsigned int serialization
template <> struct Serial::serializerImpl<uint32_t> {
    //serialize
    static void push(uint32_t& val, std::deque<uint8_t>& buffer) {
        //first pass, copy data into temporary bytes array
        uint8_t bytes[size];
        std::memcpy(bytes, &val, size);
        // reversing array to make data big endian if needed
        if (!isBigEndian()) std::reverse(bytes, bytes + size);
        //second pass, add data from bytes to buffer
        buffer.insert(buffer.end(), bytes, bytes + size);
        
    }
    //deserialize
    static bool pull(uint32_t& val, std::deque<uint8_t>& buffer, size_t& pos) {
        //check that buffer contains enough data to deserialize
        if (pos + size > buffer.size()) return false;
        //first pass, move data from buffer to bytes array
        uint8_t bytes[size];
        std::copy(buffer.begin() + pos, buffer.begin() + pos + size, bytes);
        // reversing array to make data big endian if needed
        if (!isBigEndian()) std::reverse(bytes, bytes + size);
        //second pass, copy from bytes to val
        std::memcpy(&val, bytes, size);
        //advancing cursor
        pos += size;
        //return successful deserialzation
        return true;
    }
    private:
        //size of data type
        static const uint32_t size = 4;
};

//char serialization
template <> struct Serial::serializerImpl<char> {
    //serialize
    static void push(char& val, std::deque<uint8_t>& buffer) {
        //first pass
        uint8_t byte;
        std::memcpy(&byte, &val, size);
        //second pass
        buffer.push_back(byte);
    }
    //deserialzie
    static bool pull(char& val, std::deque<uint8_t>& buffer, size_t& pos) {
        //check that buffer contains enough data to deserialize
        if (pos + size > buffer.size()) return false;
        //first pass
        uint8_t byte;
        byte = buffer[pos];
        //second pass
        std::memcpy(&val, &byte, size);
        //advancing cursor
        pos++;
        //return successful deserialzation
        return true;
    }
    private:
        //size of data type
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
    static bool pull(std::string& val, std::deque<uint8_t>& buffer, size_t& pos) {
        //deserialize char vector
        std::vector<char> vect;
        if (!deserialize(vect, buffer, pos)) return false;
        //use range constructor to copy char vector to string
        val = std::string(vect.begin(), vect.end());
        //return successful deserialzation
        return true;
    }
};
#endif