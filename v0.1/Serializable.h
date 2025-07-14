#include "Sublist.h"
using namespace std;

class Serializable {
    public:
        //primitive type serialization and deserialization
        template <typename T>
        static void serialize(ofstream& f, T& val);
        template <typename T>
        static void deserialize(ifstream& f, T& val);


        //vector serialization and deserialization
        template <typename T>
        static void serialize(ofstream& f, vector<T>& val);
        template <typename T>
        static void deserialize(ifstream& f, vector<T>& val);
        
        //array serialization and deserialization
        template <typename T>
        static void serialize(ofstream& f, T (&val)[]);
        template <typename T>
        static void deserialize(ifstream& f, T (&val)[]);

        

       
};

//primitive type serialization and deserialization
template <typename T>
void Serializable::serialize(ofstream& f, T& val) {
    f.write(reinterpret_cast<char*>(&val), sizeof(val));
}

template <typename T>
void Serializable::deserialize(ifstream& f, T& val) {
    f.read(reinterpret_cast<char*>(&val), sizeof(val));
}

//vector serialization and deserialization
template <typename T>
void Serializable::serialize(ofstream& f, vector<T>& val) {
    auto size = val.size();
    serialize(f, size);
    for (T& dat : val) {
        serialize(f, dat);
    }
}

template <typename T>
void Serializable::deserialize(ifstream& f, vector<T>& val) {
    decltype(val.size()) size;
    deserialize(f, size);
    val.resize(size);
    for (T& dat : val) {
        deserialize(f, dat);
    }
}

//array serialization and deserialization
template <typename T>
void Serializable::serialize(ofstream& f, T (&val)[]) {
    for (T& dat : val) {
        serialize(f, dat);
    }
}

template <typename T>
void Serializable::deserialize(ifstream& f, T (&val)[]) {
    for (T& dat : val) {
        deserialize(f, dat);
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
void Serializable::serialize<string>(ofstream& f, string& val) {
    vector<char> vect(val.begin(), val.end());
    serialize(f, vect);
}

template <>
void Serializable::deserialize<string>(ifstream& f, string& val) {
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
void Serializable::serialize<Task>(ofstream& f, Task& val) {
    serialize(f, val.name);
    serialize(f, val.description);
    serialize(f, val.dueDate);
    serialize(f, val.priority);
}

template <>
void Serializable::deserialize<Task>(ifstream& f, Task& val) {
    deserialize(f, val.name);
    deserialize(f, val.description);
    deserialize(f, val.dueDate);
    deserialize(f, val.priority);
}

template <>
void Serializable::serialize<List>(ofstream& f, List& val) {
    serialize(f, val.name);
    serialize(f, val.description);
    serialize(f, val.tasks);
}

template <>
void Serializable::deserialize<List>(ifstream& f, List& val) {
    deserialize(f, val.name);
    deserialize(f, val.description);
    deserialize(f, val.tasks);
}



