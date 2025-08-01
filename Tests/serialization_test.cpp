#include "SaveFile.h"
#include <iostream>



struct testStruct {
    uint32_t a;
    int32_t b;
    char c;
    std::string s;
    char f;

    testStruct(
        uint32_t ai, 
        int32_t bi, 
        char ci, 
        std::string si,
        char fi
        ) {

        a = ai;
        b = bi;
        c = ci;
        s = si;
        f = fi;
    }

    testStruct() {
        a = 0;
        b = 0;
        c = 't';
        s = "";
        f = 'e';
    }

    template <typename Reporter> void report(Reporter& reporter) {
        reporter(a, 1);
        reporter(b, 2);
        reporter(c, 3);
        reporter(s, 4);
        reporter(f, 5);
    }

    friend std::ostream& operator<<(std::ostream& os, const testStruct& t) {
        os << 
        t.a << 
        t.b << 
        t.c << 
        t.s <<
        t.f << 
        std::endl;
        return os;
    }
};

void printBuf(std::deque<uint8_t> buffer) {
    for (uint8_t d : buffer) {
        std::cout << (int)(d) << std::endl;
    }
}

int main() {
    SaveFile s;

    int32_t testint = 20;
    std::string test= "";
    testStruct t = testStruct();
    
    s.read(testint);
    s.read(test);
    s.read(t);

    std::cout << testint << std::endl;
    std::cout << test << std::endl;
    std::cout << t << std::endl;
   
    
    testint = 352;
    test = "mofango";
    t = testStruct(
        1, 
        2, 
        'd', 
        "testme",
        'l'
        );

    s.write(testint);
    s.write(test);
    s.write(t);

    return 0;
}