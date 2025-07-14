#include "Serializable.h"

using namespace std;

int main() {
    ofstream file("test.bin", ios::binary);
    int sigma[5] = {1,2,3,4,5};
    Serializable::serialize(file, sigma);
    string mystring = "sigma";
    Serializable::serialize(file, mystring);
    Task value("sig", "sig", 4, 4);
    Serializable::serialize(file, value);
    file.close();

    
    string string2;
    ifstream myfile("test.bin", ios::binary);
    int rizzy[5];
    Serializable::deserialize(myfile, rizzy);
    Serializable::deserialize(myfile, string2);
    Task other;
    Serializable::deserialize(myfile, other);
    for (auto& slime : rizzy) {
        cout << slime << endl;
    }
    cout << string2 << endl;
    cout << other << endl;
    
    return 0;
}