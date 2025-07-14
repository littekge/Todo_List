/* Gabe Litteken
 * 6/16/2025
 * 
 * Class that can serialize all non-pointer data types. 
 * 
 */

#ifndef SERIAL
#define SERIAL
//Include all project classes here
#include "List.h"
#include "Task.h"

#include <bit>
#include <type_traits>

using namespace std;

class Serializer {
    private:
        ifstream in;
        ofstream out;
        string name;
        string tempName;
    public:
        //constructor/destructor
        Serializer(string fileName);
        ~Serializer();

        //endian conversion
        template <typename T>
        T swapEndian(T val);

        //primitive type serialization and deserialization
        template <typename T>
        void serialize(T& val);
        template <typename T>
        void deserialize(T& val);

        //vector serialization and deserialization
        template <typename T>
        void serialize(vector<T>& val);
        template <typename T>
        void deserialize(vector<T>& val);
        
        //array serialization and deserialization
        template <typename T>
        void serialize(T (&val)[]);
        template <typename T>
        void deserialize(T (&val)[]);

        
};

//constructor
Serializer::Serializer(string fileName) {
    name = fileName;
    tempName = name + ".tmp";
    in.open(name, ios::binary);
    out.open(name + ".tmp", ios::binary);
}

//destructor
Serializer::~Serializer() {
    in.close();
    out.close();
    in.open(name + ".tmp", ios::binary);
    out.open(name, ios::binary);
    out << in.rdbuf();
    in.close();
    out.close();
    remove(tempName.c_str());
}

template <typename T>
T Serializer::swapEndian(T val) {
    static_assert(is_trivially_copyable_v<T>, "Type must be trivially copyable");
    if constexpr (endian::native == endian::big) {
        return val;
    } else if constexpr (endian::native == endian::little) {
        T result;
        uint8_t* src = reinterpret_cast<uint8_t*>(&val);
        uint8_t* dst = reinterpret_cast<uint8_t*>(&result);
        for (size_t i = 0; i < sizeof(T); ++i) {
            dst[i] = src[sizeof(T) - 1 - i];
        }
        return result;
    }
}

//primitive type serialization and deserialization
template <typename T>
void Serializer::serialize(T& val) {
    if (sizeof(T) > 1) {
        val = swapEndian(val);
    }
    out.write(reinterpret_cast<char*>(&val), sizeof(val));
}

template <typename T>
void Serializer::deserialize(T& val) {
    in.read(reinterpret_cast<char*>(&val), sizeof(val));
    if (sizeof(T) > 1) {
        val = swapEndian(val);
    } 
}

//vector serialization and deserialization
template <typename T>
void Serializer::serialize(vector<T>& val) {
    auto size = val.size();
    serialize(size);
    for (T& dat : val) {
        serialize(dat);
    }
}

template <typename T>
void Serializer::deserialize(vector<T>& val) {
    decltype(val.size()) size;
    deserialize(size);
    val.resize(size);
    for (T& dat : val) {
        deserialize(dat);
    }
}

//array serialization and deserialization
template <typename T>
void Serializer::serialize(T (&val)[]) {
    for (T& dat : val) {
        serialize(dat);
    }
}

template <typename T>
void Serializer::deserialize(T (&val)[]) {
    for (T& dat : val) {
        deserialize(dat);
    }
}

/*
serialization specialization template:
template <>
static void serialize<INSERT_HERE>(INSERT_HERE& val) {

}

deserialization specialization template:
template <>
static void deserialize<INSERT_HERE>(INSERT_HERE& val) {
    
}       
*/

// ---------- Default Specializations ----------

//string serialization and deserialization
template <> 
void Serializer::serialize<string>(string& val) {
    vector<char> vect(val.begin(), val.end());
    serialize(vect);
}

template <>
void Serializer::deserialize<string>(string& val) {
    vector<char> vect;
    deserialize(vect);
    string result = "";
    for (char c : vect) {
        result += c;
    }
    val = result;
}

// ---------- Project Specific Specializations ----------
/* add serialization methods for user defined structs and classes here.
 * fields may not include pointers, but arrays, vectors, and primatives
 * are all valid.
 * 
 * for a project specific specialization, simply call the serializer and 
 * deserializer on each field in order
 *
 */

template <>
void Serializer::serialize<Task>(Task& val) {
    serialize(val.name);
    serialize(val.description);
    serialize(val.dueDate);
    serialize(val.priority);
}

template <>
void Serializer::deserialize<Task>(Task& val) {
    deserialize(val.name);
    deserialize(val.description);
    deserialize(val.dueDate);
    deserialize(val.priority);
}

template <>
void Serializer::serialize<List>(List& val) {
    serialize(val.name);
    serialize(val.description);
    serialize(val.tasks);
    serialize(val.subLists);
}

template <>
void Serializer::deserialize<List>(List& val) {
    deserialize(val.name);
    deserialize(val.description);
    deserialize(val.tasks);
    deserialize(val.subLists);
}

#endif

