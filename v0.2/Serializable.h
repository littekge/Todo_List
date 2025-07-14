#include "Task.h"
using namespace std;

class Serializable {
    public:
        //primitive type serialization and deserialization
        template <typename T>
        static void serialize(fstream& f, T& val);
        template <typename T>
        static void deserialize(fstream& f, T& val);

        //vector serialization and deserialization
        template <typename T>
        static void serialize(fstream& f, vector<T>& val);
        template <typename T>
        static void deserialize(fstream& f, vector<T>& val);
        
        //vector serialization and deserialization
        template <typename T>
        static void serialize(fstream& f, vector<T*>& val);
        template <typename T>
        static void deserialize(fstream& f, vector<T*>& val);
        
        //array serialization and deserialization
        template <typename T>
        static void serialize(fstream& f, T (&val)[]);
        template <typename T>
        static void deserialize(fstream& f, T (&val)[]);

};

//primitive type serialization and deserialization
template <typename T>
void Serializable::serialize(fstream& f, T& val) {
    f.write(reinterpret_cast<char*>(&val), sizeof(val));
}

template <typename T>
void Serializable::deserialize(fstream& f, T& val) {
    f.read(reinterpret_cast<char*>(&val), sizeof(val));
}

//vector serialization and deserialization
template <typename T>
void Serializable::serialize(fstream& f, vector<T>& val) {
    auto size = val.size();
    serialize(f, size);
    for (T& dat : val) {
        serialize(f, dat);
    }
}

template <typename T>
void Serializable::deserialize(fstream& f, vector<T>& val) {
    decltype(val.size()) size;
    deserialize(f, size);
    val.resize(size);
    for (T& dat : val) {
        deserialize(f, dat);
    }
}

//array serialization and deserialization
template <typename T>
void Serializable::serialize(fstream& f, T (&val)[]) {
    for (T& dat : val) {
        serialize(f, dat);
    }
}

template <typename T>
void Serializable::deserialize(fstream& f, T (&val)[]) {
    for (T& dat : val) {
        deserialize(f, dat);
    }
}

/*
serialization specialization template:
template <>  void serialize<INSERT_HERE>(oINSERT_HERE& val) {

}

deserialization specialization template:
template <>  void deserialize<string>(istring& val) {
    
}       
*/

// ---------- Default Specializations ----------
template <> 
void Serializable::serialize<string>(fstream& f, string& val) {
    vector<char> vect(val.begin(), val.end());
    serialize(f, vect);
}

template <>
void Serializable::deserialize<string>(fstream& f, string& val) {
    vector<char> vect;
    deserialize(f, vect);
    string result = "";
    for (char c : vect) {
        result += c;
    }
    val = result;
}

// ---------- Program Specific Implementations ----------

template <>
void Serializable::serialize<Task>(fstream& f, Task& val) {
    serialize(f, val.name);
    serialize(f, val.description);
    serialize(f, val.dueDate);
    serialize(f, val.priority);
}

template <>
void Serializable::deserialize<Task>(fstream& f, Task& val) {
    deserialize(f, val.name);
    deserialize(f, val.description);
    deserialize(f, val.dueDate);
    deserialize(f, val.priority);
}

template <>
void Serializable::serialize<List>(fstream& f, List& val) {
    serialize(f, val.name);
    serialize(f, val.description);
    serialize(f, val.content);
}

template <>
void Serializable::deserialize<List>(fstream& f, List& val) {
    deserialize(f, val.name);
    deserialize(f, val.description);
    deserialize(f, val.content);
}



