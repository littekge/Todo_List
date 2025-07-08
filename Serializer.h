/* Gabe Litteken
 * 6/16/2025
 * 
 * Class that can serialize all non-pointer data types. 
 * 
 */

#ifndef SERIAL
#define SERIAL

#include <iostream>

class Serializer {
    private:
        //file handling variables
        std::ifstream in;
        std::ofstream out;
        std::string fileName;

        //template struct that by default serializes classes (calls serialize and deserialize reporters)
        template <typename T> struct serializerImpl;

        //reporter structs that allow classes to report and serialize/deserialize their fields
        struct serializeReporter;
        struct deserializeReporter;

    public:
        //constructor and destructor
        Serializer();
        ~Serializer();

        //only public member functions of the Serializer, everything else should be handled internally within the class
        template <typename T> void serialize(const T& val);
        template <typename T> bool deserialize(const T& val);
};

//call to serialize a variable
template <typename T> void Serializer::serialize(const T& val) {
    //calls a different struct based on the type of T
    serializerImpl<T>::push(val);
}

//call to deserialize a variable
template <typename T> bool Serializer::deserialize(const T& val) {
    //calls a different struct based on the type of T
    return serializerImpl<T>::pull(val);
}

//default implementation of serializerImpl assumes that val is a class/struct with a templated reporter method
template <typename T> struct Serializer::serializerImpl {
    //serialize
    static void push(T& val) {
        serializeReporter r;
        val.report(r);
    }
    //deserialize
    static bool pull(T& val) {
        deserializeReporter r;
        val.report(r);
    }
};

//templated operator method that will serialize each field that a class/struct reports
struct Serializer::serializeReporter {
    template <typename T> void operator()(const T& val) {
        serialize(val);
    }
};

//templated operator method that will deserialize each field that a class/struct reports
struct Serializer::deserializeReporter {
    bool ok = true;
    template <typename T> void operator()(const T& val) {
        if (!deserialize(val)) ok = false;
    }
};

//todo: add partial specialization that handles arrays/vectors

/* ---------- Specializations ---------- */
//specializations of the serializerImpl struct that handle serialization of primatives

#endif
