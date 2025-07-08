/* Gabe Litteken
 * 6/16/2025
 * 
 * Class that can serialize all non-pointer data types. 
 * 
 */


//Include all project classes here
#include "List.h"
#include "Task.h"

//header guard
#ifndef SERIAL
#define SERIAL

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
    in.open(name, ios::binary);
    
    out << in.rdbuf();
    name = fileName;
    tempName = name + ".tmp";
    in.open(name, ios::binary);
    out.open(name + ".tmp", ios::binary);
}

//destructor
Serializer::~Serializer() {
    in.close();
    out.close();
    
    in.close();
    out.close();
    remove(tempName.c_str());
}

//primitive type serialization and deserialization
template <typename T>
void Serializer::serialize(T& val) {
    out.write(reinterpret_cast<char*>(&val), sizeof(val));
}

template <typename T>
void Serializer::deserialize(T& val) {
    in.read(reinterpret_cast<char*>(&val), sizeof(val));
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
static void serialize<INSERT_HERE>(ofstream& f, INSERT_HERE& val) {

}

deserialization specialization template:
template <>
static void deserialize<string>(ifstream& f, string& val) {
    
}       
*/

// ---------- Default Specializations ----------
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
}

template <>
void Serializer::deserialize<List>(List& val) {
    deserialize(val.name);
    deserialize(val.description);
    deserialize(val.tasks);
}

#endif

